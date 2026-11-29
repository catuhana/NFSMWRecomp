#include "BlackEdition.hpp"

namespace NFSMW::Patches {

auto BlackEdition::Install(rex::kernel::GuestMemory &memory,
                           const Settings &settings) -> rex::ScopeGuard {
  if (settings.black_edition.Get()) {
    Apply(memory);
  }

  return {};
}

void BlackEdition::Apply(rex::kernel::GuestMemory &memory) noexcept {
  (void)memory.Store<std::uint8_t>(kFlagVirtualAddress, 1);
}

} // namespace NFSMW::Patches
