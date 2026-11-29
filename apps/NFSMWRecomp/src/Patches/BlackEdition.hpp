#pragma once

#include <rex/kernel/guest_memory.h>
#include <rex/setting.h>
#include <rex/utility.h>

#include <cstdint>

namespace NFSMW::Patches {

struct BlackEdition {
  struct Settings : rex::SettingOwner {
    Settings() : SettingOwner("patches") {}

    REX_SETTING(bool, black_edition, true, "Enable Black Edition content",
                rex::kRequiresRestart);
  };

  static constexpr std::uint32_t kFlagVirtualAddress = 0x82A2CE06;

  static auto Install(rex::kernel::GuestMemory &memory,
                      const Settings &settings) -> rex::ScopeGuard;
  static void Apply(rex::kernel::GuestMemory &memory) noexcept;
};

} // namespace NFSMW::Patches
