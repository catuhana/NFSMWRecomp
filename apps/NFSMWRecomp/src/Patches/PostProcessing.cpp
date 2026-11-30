#include "PostProcessing.hpp"

#include "../Patches.hpp"

#include <rex/kernel/guest_memory.h>
#include <rex/logging/log_category.h>
#include <rex/result.h>
#include <rex/utility.h>

#include <cstdint>

namespace NFSMW::Patches {

static_assert(Patch<PostProcessing>);

auto PostProcessing::Install(rex::kernel::GuestMemory &memory,
                             Settings &settings)
    -> rex::Result<rex::ScopeGuard> {
  REX_TRY_VOID(SetDisabled(memory, settings.disable_post_processing.Get()));
  return settings.disable_post_processing.OnChange(
      [&memory](const bool &disabled) -> void {
        if (auto res = SetDisabled(memory, disabled); !res) {
          REXLOG_ERROR("Failed to update post-processing patch: {}",
                       res.error().GetDescription());
        }
      });
}

auto PostProcessing::SetDisabled(rex::kernel::GuestMemory &memory,
                                 bool disabled) -> rex::Result<void> {
  return memory.Store<std::uint8_t>(
      kFlagVirtualAddress, disabled ? std::uint8_t{0} : std::uint8_t{1});
}

} // namespace NFSMW::Patches
