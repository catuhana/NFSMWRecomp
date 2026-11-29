#include "PostProcessing.hpp"

namespace NFSMW::Patches {

auto PostProcessing::Install(rex::kernel::GuestMemory &memory,
                             Settings &settings) -> rex::ScopeGuard {
  return settings.disable_post_processing.Bind(
      [&memory](const bool &disabled) noexcept -> void {
        SetDisabled(memory, disabled);
      });
}

void PostProcessing::SetDisabled(rex::kernel::GuestMemory &memory,
                                 bool disabled) noexcept {
  (void)memory.Store<std::uint8_t>(kFlagVirtualAddress, disabled ? 0 : 1);
}

} // namespace NFSMW::Patches
