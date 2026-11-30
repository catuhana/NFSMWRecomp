#pragma once

#include <rex/kernel/guest_memory.h>
#include <rex/result.h>
#include <rex/setting.h>

#include <cstdint>

namespace NFSMW::Patches {

struct BlackEdition {
  struct Settings final : rex::SettingOwner {
    Settings() : SettingOwner("patches") {}

    REX_SETTING(bool, black_edition, true, "Enable Black Edition content",
                rex::kRequiresRestart);
  };

  static constexpr std::uint32_t kFlagVirtualAddress = 0x82A2CE06;

  [[nodiscard]] static auto Install(rex::kernel::GuestMemory &memory,
                                    const Settings &settings)
      -> rex::Result<void>;
  [[nodiscard]] static auto Apply(rex::kernel::GuestMemory &memory)
      -> rex::Result<void>;
};

} // namespace NFSMW::Patches
