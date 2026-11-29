#include "ISOExtract.hpp"

#include <rex/filesystem/file_system.h>
#include <rex/filesystem/file_system_factory.h>
#include <rex/module.h>
#include <rex/types.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

using rex::operator""_MiB;

namespace NFSMW::ISOExtract {

namespace {

constexpr std::string_view kMountRoot = "game:";

[[nodiscard]] auto ExtractFile(rex::filesystem::IFileSystem &fs,
                               const rex::filesystem::FileStat &stat,
                               const std::filesystem::path &destination,
                               Progress &progress) -> Result<void> {
  auto opened = fs.Open(stat.absolute_path,
                        rex::filesystem::OpenOptions{.require_file = true});
  if (!opened) {
    return std::unexpected(Error::CouldNotReadSourceFile);
  }

  std::ofstream out_file(destination, std::ios::binary | std::ios::trunc);
  if (!out_file.is_open()) {
    return std::unexpected(Error::CouldNotWriteDestinationFile);
  }

  constexpr std::size_t kBufferSize = 4_MiB;
  std::vector<std::uint8_t> buffer(kBufferSize);

  std::uint64_t remaining = stat.size;
  std::uint64_t offset = 0;
  while (remaining > 0) {
    const std::size_t bytes_to_read =
        static_cast<std::size_t>(std::min<std::uint64_t>(remaining, kBufferSize));

    auto read_res = opened->file->Read(
        std::span<rex::u8>(buffer.data(), bytes_to_read), offset);
    if (!read_res || *read_res == 0) {
      return std::unexpected(Error::CouldNotReadSourceFile);
    }

    const std::size_t bytes_read = *read_res;
    out_file.write(reinterpret_cast<const char *>(buffer.data()),
                   static_cast<std::streamsize>(bytes_read));
    if (!out_file.good()) {
      return std::unexpected(Error::CouldNotWriteDestinationFile);
    }

    offset += bytes_read;
    remaining -= bytes_read;
    progress.AddProcessedBytes(bytes_read);
  }

  return {};
}

[[nodiscard]] auto ExtractEntries(rex::filesystem::IFileSystem &fs,
                                  const std::filesystem::path &destination,
                                  Progress &progress) -> Result<void> {
  struct PendingDir {
    std::string guest_path;
    std::filesystem::path destination;
  };

  std::vector<PendingDir> pending_dirs{
      {.guest_path = std::string(kMountRoot), .destination = destination}};
  while (!pending_dirs.empty()) {
    auto pending = std::move(pending_dirs.back());
    pending_dirs.pop_back();

    auto dir_res = fs.List(pending.guest_path, "");
    if (!dir_res) {
      return std::unexpected(Error::CouldNotReadSourceFile);
    }

    while (auto child = (*dir_res)->Next()) {
      auto destination_path = pending.destination / child->name;

      if (rex::filesystem::HasFlags(
              child->attributes, rex::filesystem::FileAttributes::kDirectory)) {
        std::error_code error_code;
        std::filesystem::create_directories(destination_path, error_code);
        if (error_code) {
          return std::unexpected(Error::CouldNotCreateDirectories);
        }

        pending_dirs.push_back(
            {.guest_path = std::move(child->absolute_path),
             .destination = std::move(destination_path)});
      } else {
        if (auto result = ExtractFile(fs, *child, destination_path, progress);
            !result.has_value()) {
          return result;
        }
      }
    }
  }

  return {};
}

} // namespace

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto Extract(const std::filesystem::path &iso_path,
             const std::filesystem::path &destination, Progress &progress)
    -> Result<void> {
  auto *factory = REX_INTERFACE(rex::filesystem::IFileSystemFactory);
  if (factory == nullptr) {
    return std::unexpected(Error::CouldNotInitialiseDevice);
  }

  auto fs = factory->Create();
  if (!fs || !fs->Mount(rex::filesystem::MountEntry{
                 .path = std::string(kMountRoot),
                 .type = rex::filesystem::ProviderType::kDiscImage,
                 .source = iso_path,
             })) {
    return std::unexpected(Error::CouldNotInitialiseDevice);
  }

  std::error_code error_code;
  std::filesystem::create_directories(destination, error_code);
  if (error_code) {
    return std::unexpected(Error::CouldNotCreateDirectories);
  }

  std::vector<std::string> pending_dirs{std::string(kMountRoot)};
  while (!pending_dirs.empty()) {
    auto dir_path = std::move(pending_dirs.back());
    pending_dirs.pop_back();

    auto dir_res = fs->List(dir_path, "");
    if (!dir_res) {
      return std::unexpected(Error::CouldNotReadSourceFile);
    }

    while (auto child = (*dir_res)->Next()) {
      if (rex::filesystem::HasFlags(
              child->attributes, rex::filesystem::FileAttributes::kDirectory)) {
        pending_dirs.push_back(std::move(child->absolute_path));
      } else {
        progress.AddTotalBytes(child->size);
      }
    }
  }

  const auto space = std::filesystem::space(destination);
  if (space.available < progress.GetTotalBytes()) {
    return std::unexpected(Error::NotEnoughDiskSpace);
  }

  if (auto result = ExtractEntries(*fs, destination, progress);
      !result.has_value()) {
    return result;
  }

  std::ofstream marker(destination / kCompleteMarker,
                       std::ios::binary | std::ios::trunc);
  if (!marker.is_open()) {
    return std::unexpected(Error::CouldNotWriteDestinationFile);
  }

  return {};
}

} // namespace NFSMW::ISOExtract
