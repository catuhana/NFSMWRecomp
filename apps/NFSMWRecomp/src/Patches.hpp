#pragma once

#include <rex/kernel/guest_memory.h>
#include <rex/setting.h>
#include <rex/utility.h>

#include <concepts>
#include <tuple>
#include <type_traits>
#include <vector>

// TODO: Fix `Install` signature, currently it ignores
// errors.

namespace NFSMW::Patches {

template <typename T>
concept Patch =
    std::is_base_of_v<rex::SettingOwner, typename T::Settings> &&
    requires(rex::kernel::GuestMemory &memory, typename T::Settings &settings) {
      { T::Install(memory, settings) } -> std::same_as<rex::ScopeGuard>;
    };

template <Patch... TPatches> class Registry {
public:
  [[nodiscard]] auto InstallAll(rex::kernel::GuestMemory &memory)
      -> std::vector<rex::ScopeGuard> {
    std::vector<rex::ScopeGuard> guards(sizeof...(TPatches));

    (guards.push_back(TPatches::Install(
         memory, std::get<typename TPatches::Settings>(settings_))),
     ...);

    return guards;
  }

private:
  std::tuple<typename TPatches::Settings...> settings_;
};

} // namespace NFSMW::Patches

#include "Patches/BlackEdition.hpp"   // IWYU pragma: export
#include "Patches/PostProcessing.hpp" // IWYU pragma: export
