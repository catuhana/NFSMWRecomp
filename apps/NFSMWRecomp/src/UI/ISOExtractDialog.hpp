#pragma once

#include <beman/cstring_view/cstring_view.hpp>

#include "../ISOExtract.hpp"

#include <rex/ui/ui_system.h>

#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <utility>
#include <variant>

namespace NFSMW::UI::ISOExtract {

namespace csv = beman::cstring_view;

namespace Extraction = ::NFSMW::ISOExtract;

class Dialog : public rex::ui::DialogBase {
public:
  explicit Dialog(std::filesystem::path game_data_root,
                  std::function<void()> on_complete)
      : game_data_root_(std::move(game_data_root)),
        on_complete_(std::move(on_complete)) {}

  [[nodiscard]] static constexpr csv::cstring_view
  to_string(Extraction::Error error) noexcept {
    switch (error) {
    case Extraction::Error::CouldNotInitialiseDevice:
      return "Could not initialise disc image device.";
    case Extraction::Error::CouldNotCreateDirectories:
      return "Could not create destination directories.";
    case Extraction::Error::CouldNotReadSourceFile:
      return "Could not read a source file from the disc image.";
    case Extraction::Error::CouldNotWriteDestinationFile:
      return "Could not write a file to the install directory.";
    case Extraction::Error::NotEnoughDiskSpace:
      return "Not enough free disk space to extract the game files.";
    default:
      return "Unknown extraction error.";
    }
  }

  bool Draw(ImGuiIO &io) override;

private:
  struct States {
    struct SelectISO {
      std::optional<Extraction::Error> last_error = std::nullopt;
    };

    struct Browsing {
      std::future<std::optional<std::filesystem::path>> path_future;
    };

    struct Extracting {
      std::shared_ptr<Extraction::Progress> progress;
      std::future<Extraction::Result<void>> task;
    };
  };

  using State =
      std::variant<States::SelectISO, States::Browsing, States::Extracting>;

  auto Render(ImGuiIO &io) -> std::optional<bool>;
  auto Update(bool select_clicked) -> bool;

  [[nodiscard]] static auto PromptForISO()
      -> std::optional<std::filesystem::path>;
  auto LaunchFilePicker() -> std::future<std::optional<std::filesystem::path>>;

  std::filesystem::path game_data_root_;
  std::function<void()> on_complete_;

  State state_ = States::SelectISO{};
};

} // namespace NFSMW::UI::ISOExtract
