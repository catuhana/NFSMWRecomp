#pragma once

#include "Patches.hpp"

#include <rex/app/title_app.h>
#include <rex/utility.h>

#include <vector>

namespace NFSMW {

class App : public rex::app::TitleApp {
public:
  App();

  [[nodiscard]] bool NeedsInstall() const noexcept { return needs_install_; }

protected:
  [[nodiscard]] auto OnConfigure(rex::SettingsRegistry &settings)
      -> rex::Result<void> override;
  [[nodiscard]] auto OnInit() -> rex::Result<void> override;
  [[nodiscard]] auto OnTitleLaunch(rex::kernel::TitleRuntime &title)
      -> rex::Result<void> override;
  void OnStop() override;

private:
  Patches::Registry<Patches::PostProcessing, Patches::BlackEdition> patches_;
  std::vector<rex::ScopeGuard> patch_guards_;
  bool needs_install_ = false;
};

} // namespace NFSMW
