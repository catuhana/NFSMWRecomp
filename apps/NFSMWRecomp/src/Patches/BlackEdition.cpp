#include "BlackEdition.hpp"

#include "../Patches.hpp"

#include <rex/kernel/guest_memory.h>
#include <rex/result.h>

#include <cstdint>

namespace NFSMW::Patches {

static_assert(Patch<BlackEdition>);

auto BlackEdition::Install(rex::kernel::GuestMemory &memory,
                           const Settings &settings) -> rex::Result<void> {
  if (settings.black_edition.Get()) {
    return Apply(memory);
  }

  return rex::Ok();
}

auto BlackEdition::Apply(rex::kernel::GuestMemory &memory)
    -> rex::Result<void> {
  return memory.Store<std::uint8_t>(kFlagVirtualAddress, std::uint8_t{1});
}

} // namespace NFSMW::Patches
