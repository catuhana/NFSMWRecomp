#pragma once

#include "Patches.hpp"
#include "Patches/BlackEdition.hpp"
#include "Patches/PostProcessing.hpp"

#include <rex/app/title_app.h>
#include <rex/kernel/title_runtime.h>
#include <rex/result.h>
#include <rex/settings_registry.h>

namespace NFSMW {

class App final : public rex::app::TitleApp {
public:
  App();

protected:
  [[nodiscard]] auto OnConfigure(rex::SettingsRegistry &settings)
      -> rex::Result<void> override;
  [[nodiscard]] auto OnTitleLaunch(rex::kernel::TitleRuntime &title)
      -> rex::Result<void> override;
  void OnStop() override;

private:
  Patches::Manager<Patches::PostProcessing, Patches::BlackEdition> patches_;
};

} // namespace NFSMW
