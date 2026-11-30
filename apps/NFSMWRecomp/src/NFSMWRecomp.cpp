#include "NFSMWRecomp.hpp"

#include "generated/default/NFSMWRecomp_init.h" // IWYU pragma: keep
#include "generated/default/NFSMWRecomp_pch.h"

#include <rex/app/title_app.h>
#include <rex/kernel/title_paths.h>
#include <rex/kernel/title_runtime.h>
#include <rex/path_settings.h>
#include <rex/result.h>
#include <rex/settings_registry.h>

namespace NFSMW {

App::App() : TitleApp("NFSMWRecomp", kPPCImageConfig) {}

auto App::OnConfigure(rex::SettingsRegistry &settings) -> rex::Result<void> {
  REX_TRY_VOID(TitleApp::OnConfigure(settings));
  REX_TRY_VOID(patches_.Register(settings));

  auto &paths = REX_PATHS();
  REX_TRY_VOID(paths.user_root.Set("{app.root}/userdata"));
  REX_TRY_VOID(paths.cache_root.Set("{app.root}/cache"));
  REX_TRY_VOID(
      GetTitleRuntime().GetTitlePaths().game_root.Set("{app.root}/game"));

  return rex::Ok();
}

auto App::OnTitleLaunch(rex::kernel::TitleRuntime &title) -> rex::Result<void> {
  return patches_.Install(title.GetGuestMemory());
}

void App::OnStop() {
  TitleApp::OnStop();
  patches_.Reset();
}

} // namespace NFSMW

// NOLINTBEGIN(misc-use-anonymous-namespace,modernize-use-trailing-return-type)
REX_TITLE_APP(NFSMW::App)
// NOLINTEND(misc-use-anonymous-namespace,modernize-use-trailing-return-type)
