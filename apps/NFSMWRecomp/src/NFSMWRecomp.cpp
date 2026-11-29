#include "NFSMWRecomp.hpp"

#include "generated/default/NFSMWRecomp_init.h" // IWYU pragma: keep

#include "ISOExtract.hpp"
#include "Patches.hpp"
#include "UI/ISOExtractDialog.hpp"

#include <rex/kernel/title_paths.h>
#include <rex/path_settings.h>
#include <rex/platform/file.h>

#include <filesystem>
#include <memory>

namespace NFSMW {

App::App() : TitleApp("NFSMWRecomp", kPPCImageConfig) {}

auto App::OnConfigure(rex::SettingsRegistry &settings) -> rex::Result<void> {
  REX_TRY_VOID(TitleApp::OnConfigure(settings));

  const auto executable_folder = rex::platform::GetExecutableFolder();
  auto &paths = REX_PATHS();
  if (paths.user_root.Get().empty()) {
    REX_TRY_VOID(paths.user_root.Set(executable_folder / "userdata"));
  }
  if (paths.cache_root.Get().empty()) {
    REX_TRY_VOID(paths.cache_root.Set(executable_folder / "cache"));
  }

  auto &title_paths = GetTitleRuntime().GetTitlePaths();
  if (title_paths.game_root.Get().empty()) {
    REX_TRY_VOID(title_paths.game_root.Set(executable_folder / "game"));
  }

  return rex::Ok();
}

auto App::OnInit() -> rex::Result<void> {
  REX_TRY_VOID(TitleApp::OnInit());

  auto &title_paths = GetTitleRuntime().GetTitlePaths();
  auto game_root = title_paths.game_root.Get();
  if (game_root.empty()) {
    game_root = rex::platform::GetExecutableFolder() / "game";
    REX_TRY_VOID(title_paths.game_root.Set(game_root));
  }

  if (!std::filesystem::exists(game_root / ISOExtract::kCompleteMarker)) {
    needs_install_ = true;
    if (auto *ui = FindUI()) {
      ui->AddDialog(std::make_unique<UI::ISOExtract::Dialog>(
          game_root, [this]() noexcept { needs_install_ = false; }));
    }
  }

  return rex::Ok();
}

auto App::OnTitleLaunch(rex::kernel::TitleRuntime &title)
    -> rex::Result<void> {
  patch_guards_ = patches_.InstallAll(title.GetGuestMemory());
  return rex::Ok();
}

void App::OnStop() {
  TitleApp::OnStop();
  patch_guards_.clear();
}

} // namespace NFSMW

namespace {

int NFSMWMain(NFSMW::App &app, const rex::CLIArgList &args) {
  if (app.Init(args)) {
    while (app.NeedsInstall() && app.RunFrame()) {
    }
    if (!app.NeedsInstall() && app.LaunchTitle()) {
      app.Run();
    }
  }
  return app.Shutdown();
}

} // namespace

REX_TITLE_APP_MAIN(NFSMW::App, NFSMWMain)
