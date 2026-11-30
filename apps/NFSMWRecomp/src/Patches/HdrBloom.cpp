#include "HdrBloom.hpp"

#include "../Patches.hpp"

#include <rex/kernel/guest_memory.h>
#include <rex/logging/log_category.h>
#include <rex/result.h>
#include <rex/utility.h>

#include <cstdint>

namespace NFSMW::Patches {

static_assert(Patch<HdrBloom>);

auto HdrBloom::Install(rex::kernel::GuestMemory &memory, Settings &settings)
    -> rex::Result<rex::ScopeGuard> {
  REX_TRY_VOID(SetDisabled(memory, settings.disable_hdr_bloom.Get()));
  return settings.disable_hdr_bloom.OnChange(
      [&memory](const bool &disabled) -> void {
        if (auto res = SetDisabled(memory, disabled); !res) {
          REXLOG_ERROR("Failed to update HDR bloom patch: {}",
                       res.error().GetDescription());
        }
      });
}

auto HdrBloom::SetDisabled(rex::kernel::GuestMemory &memory, bool disabled)
    -> rex::Result<void> {
  return memory.Store<std::uint8_t>(
      kFlagVirtualAddress, disabled ? std::uint8_t{0} : std::uint8_t{1});
}

} // namespace NFSMW::Patches
