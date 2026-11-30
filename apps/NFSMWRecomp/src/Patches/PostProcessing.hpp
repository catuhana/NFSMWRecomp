#pragma once

#include <rex/kernel/guest_memory.h>
#include <rex/result.h>
#include <rex/setting.h>
#include <rex/utility.h>

#include <cstdint>

namespace NFSMW::Patches {

struct PostProcessing {
  struct Settings final : rex::SettingOwner {
    Settings() : SettingOwner("patches") {}

    REX_SETTING(bool, disable_post_processing, false,
                "Disable post-processing effects");
  };

  static constexpr std::uint32_t kFlagVirtualAddress = 0x828F48B2;

  [[nodiscard]] static auto Install(rex::kernel::GuestMemory &memory,
                                    Settings &settings)
      -> rex::Result<rex::ScopeGuard>;
  [[nodiscard]] static auto SetDisabled(rex::kernel::GuestMemory &memory,
                                        bool disabled) -> rex::Result<void>;
};

} // namespace NFSMW::Patches
