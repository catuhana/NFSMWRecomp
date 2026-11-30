#pragma once

#include <rex/kernel/guest_memory.h>
#include <rex/result.h>
#include <rex/setting.h>
#include <rex/settings_registry.h>
#include <rex/utility.h>

#include <concepts>
#include <cstddef>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>

namespace NFSMW::Patches {

template <typename T>
concept PatchResult = std::same_as<T, rex::Result<void>> ||
                      std::same_as<T, rex::Result<rex::ScopeGuard>>;

template <typename T>
concept ConfigurablePatch =
    requires { typename T::Settings; } &&
    std::derived_from<typename T::Settings, rex::SettingOwner> &&
    requires(rex::kernel::GuestMemory &memory, T::Settings &settings) {
      { T::Install(memory, settings) } -> PatchResult;
    };

template <typename T>
concept StatelessPatch = (!requires { typename T::Settings; }) &&
                         requires(rex::kernel::GuestMemory &memory) {
                           { T::Install(memory) } -> PatchResult;
                         };

template <typename T>
concept Patch = ConfigurablePatch<T> || StatelessPatch<T>;

namespace detail {

template <typename TPatch> struct PatchSlot {
  using Type = std::monostate;
};

template <ConfigurablePatch TPatch> struct PatchSlot<TPatch> {
  using Type = typename TPatch::Settings;
};

template <typename TPatch>
using PatchSlotType = typename PatchSlot<TPatch>::Type;

} // namespace detail

template <Patch... TPatches> class Manager {
public:
  [[nodiscard]] auto Register(rex::SettingsRegistry &settings)
      -> rex::Result<void> {
    rex::Result<void> result = rex::Ok();
    std::apply(
        [&settings, &result](auto &...slot) -> void {
          static_cast<void>((RegisterOne(settings, slot, result) && ...));
        },
        settings_);
    return result;
  }

  [[nodiscard]] auto Install(rex::kernel::GuestMemory &memory)
      -> rex::Result<void> {
    std::vector<rex::ScopeGuard> new_guards;
    new_guards.reserve(sizeof...(TPatches));

    rex::Result<void> result = rex::Ok();
    InstallAll(memory, new_guards, result,
               std::index_sequence_for<TPatches...>{});
    if (!result) {
      return result;
    }

    guards_ = std::move(new_guards);
    return rex::Ok();
  }

  void Reset() noexcept { guards_.clear(); }

private:
  template <typename TSlot>
  [[nodiscard]] static auto RegisterOne(rex::SettingsRegistry &settings,
                                        TSlot &slot, rex::Result<void> &result)
      -> bool {
    if constexpr (std::derived_from<TSlot, rex::SettingOwner>) {
      result = settings.Register(slot);
      return result.has_value();
    } else {
      static_cast<void>(settings);
      static_cast<void>(slot);
      static_cast<void>(result);
      return true;
    }
  }

  template <Patch TPatch, std::size_t Index>
  [[nodiscard]] auto InstallPatch(rex::kernel::GuestMemory &memory)
      -> decltype(auto) {
    if constexpr (ConfigurablePatch<TPatch>) {
      return TPatch::Install(memory, std::get<Index>(settings_));
    } else {
      return TPatch::Install(memory);
    }
  }

  template <Patch TPatch, std::size_t Index>
  [[nodiscard]] auto InstallOne(rex::kernel::GuestMemory &memory,
                                std::vector<rex::ScopeGuard> &guards,
                                rex::Result<void> &result) -> bool {
    auto install_result = InstallPatch<TPatch, Index>(memory);
    if (!install_result) {
      result = rex::Err(std::move(install_result).error());
      return false;
    }

    if constexpr (std::same_as<decltype(install_result),
                               rex::Result<rex::ScopeGuard>>) {
      guards.push_back(std::move(*install_result));
    }
    return true;
  }

  template <std::size_t... Indices>
  void InstallAll(rex::kernel::GuestMemory &memory,
                  std::vector<rex::ScopeGuard> &guards,
                  rex::Result<void> &result,
                  std::index_sequence<Indices...> /*seq*/) {
    static_cast<void>(
        (InstallOne<TPatches, Indices>(memory, guards, result) && ...));
  }

  std::tuple<detail::PatchSlotType<TPatches>...> settings_{};
  std::vector<rex::ScopeGuard> guards_{};
};

} // namespace NFSMW::Patches
