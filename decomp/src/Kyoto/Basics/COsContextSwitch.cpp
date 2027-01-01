#include "Kyoto/Basics/COsContext.hpp"

#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CUser.hpp"
#include "nn/account.hpp"
#include "nn/oe.hpp"
#include "rstl/new.hpp"
#include "rstl/optional_object.hpp"

static int sBlocksOfRelease; // nothing reads it

// What the system last said.
static rstl::optional_object< nn::oe::OperationMode > sOperationMode;
static rstl::optional_object< nn::oe::PerformanceMode > sPerformanceMode;
static rstl::optional_object< int > sConfiguration;

static int sBoostConfiguration = nn::oe::PerformanceConfiguration_Boost;
static int sNormalConfiguration = nn::oe::PerformanceConfiguration_Normal;

void COsContext::BlockReleaseToBackground() {
  __atomic_fetch_add(&sBlocksOfRelease, 1, __ATOMIC_ACQUIRE);
}

void COsContext::UnblockReleaseToBackground() {
  __atomic_fetch_sub(&sBlocksOfRelease, 1, __ATOMIC_ACQUIRE);
}

void COsContext::EnableHomeButtonMenu(bool) {}

bool COsContext::IsDirtyShutdown() { return false; }

bool COsContext::IsDebuggerPresent() { return false; }

void COsContext::InstallForegroundStatusChangeCallback(void (*)(EProcessStatus)) {}

static COsContext::ERegion FindRegion() {
  const nn::settings::LanguageCode code = nn::oe::GetDesiredLanguage();
  for (int i = 0; i < nn::settings::GetAvailableLanguageCodeCount(); ++i) {
    const nn::settings::Language language = nn::settings::Language(i);
    if (language == code) {
      switch (language) {
      case nn::settings::Language_Japanese:
        return COsContext::kRE_Japan;
      case nn::settings::Language_AmericanEnglish:
      case nn::settings::Language_CanadianFrench:
      case nn::settings::Language_LatinAmericanSpanish:
        return COsContext::kRE_America;
      case nn::settings::Language_French:
      case nn::settings::Language_German:
      case nn::settings::Language_Italian:
      case nn::settings::Language_Spanish:
      case nn::settings::Language_Dutch:
      case nn::settings::Language_Portuguese:
      case nn::settings::Language_Russian:
      case nn::settings::Language_BritishEnglish:
        return COsContext::kRE_Europe;
      case nn::settings::Language_Chinese:
      case nn::settings::Language_SimplifiedChinese:
      case nn::settings::Language_TraditionalChinese:
        return COsContext::kRE_China;
      case nn::settings::Language_Korean:
        return COsContext::kRE_Korea;
      case nn::settings::Language_Taiwanese:
        return COsContext::kRE_Taiwan;
      }
      break;
    }
  }
  return COsContext::kRE_America;
}

static COsContext::ELanguage FindLanguage() {
  const nn::settings::LanguageCode code = nn::oe::GetDesiredLanguage();
  for (int i = 0; i < nn::settings::GetAvailableLanguageCodeCount(); ++i) {
    const nn::settings::Language language = nn::settings::Language(i);
    if (language == code) {
      switch (language) {
      case nn::settings::Language_Japanese:
        return COsContext::kLA_Japanese;
      case nn::settings::Language_AmericanEnglish:
      case nn::settings::Language_BritishEnglish:
        return COsContext::kLA_English;
      case nn::settings::Language_French:
      case nn::settings::Language_CanadianFrench:
        return COsContext::kLA_French;
      case nn::settings::Language_German:
        return COsContext::kLA_German;
      case nn::settings::Language_Italian:
        return COsContext::kLA_Italian;
      case nn::settings::Language_Spanish:
      case nn::settings::Language_LatinAmericanSpanish:
        return COsContext::kLA_Spanish;
      case nn::settings::Language_Chinese:
      case nn::settings::Language_SimplifiedChinese:
        return COsContext::kLA_SimplifiedChinese;
      case nn::settings::Language_Korean:
        return COsContext::kLA_Korean;
      case nn::settings::Language_Dutch:
        return COsContext::kLA_Dutch;
      case nn::settings::Language_Portuguese:
        return COsContext::kLA_Portuguese;
      case nn::settings::Language_Russian:
        return COsContext::kLA_Russian;
      case nn::settings::Language_Taiwanese:
        return COsContext::kLA_Taiwanese;
      case nn::settings::Language_TraditionalChinese:
        return COsContext::kLA_TraditionalChinese;
      }
      break;
    }
  }
  return COsContext::kLA_English;
}

COsContext::COsContext() : mHardwareMode(NHardwareContext::kM_Console), mQuit(false), mUser(nullptr) {
  CBasics::Init();
  nn::oe::Initialize();
  nn::oe::SetPerformanceModeChangedNotificationEnabled(true);
  nn::oe::SetOperationModeChangedNotificationEnabled(true);
  nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode_Boost, sBoostConfiguration);
  nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode_Normal, sNormalConfiguration);
  CheckHardwareMode();
  nn::time::Initialize();
  nn::account::Initialize();
  SetRegion(FindRegion());
  SetLanguage(FindLanguage());
}

void COsContext::CheckHardwareMode() {
  const nn::oe::OperationMode operation = nn::oe::GetOperationMode();
  const nn::oe::PerformanceMode performance = nn::oe::GetPerformanceMode();
  const int configuration = nn::oe::GetPerformanceConfiguration(performance);
  if (sOperationMode.valid() && *sOperationMode == operation && sPerformanceMode.valid() &&
      *sPerformanceMode == performance && sConfiguration.valid() &&
      *sConfiguration == configuration) {
    return;
  }
  sOperationMode = operation;
  sPerformanceMode = performance;
  sConfiguration = configuration;
  switch (operation) {
  case nn::oe::OperationMode_Handheld:
    mHardwareMode = NHardwareContext::kM_Handheld;
    break;
  case nn::oe::OperationMode_Console:
    mHardwareMode = NHardwareContext::kM_Console;
    break;
  }
}

COsContext::~COsContext() {
  if (mUser != nullptr) {
    delete mUser;
    mUser = nullptr;
  }
}

void COsContext::Shutdown() {
  nn::time::Finalize();
  CBasics::Shutdown();
}

void COsContext::Update() {
  uint message;
  while (nn::oe::TryPopNotificationMessage(&message)) {
    switch (message) {
    case nn::oe::Message_OperationModeChanged:
    case nn::oe::Message_PerformanceModeChanged:
      CheckHardwareMode();
      break;
    }
  }
}

COsMouseState COsContext::GetOsMouseState() const { return COsMouseState(); }

bool COsContext::GetInFocus() const { return true; }

void COsContext::SetCaptureMouse(bool) {}

void COsContext::SetKeyDown(ushort, bool) {}

void COsContext::SetKeyUp(ushort, bool) {}

COsKeyState COsContext::GetOsKeyState(int key) const { return COsKeyState(key); }

bool COsContext::EnumerateChangedKeys(const bool (*)(const COsKeyState&, void*), void*) const {
  return false;
}

void COsContext::ClrChangedKeys() const {}

void COsContext::BeginFrame() {}

void COsContext::EndFrame() {}

uint COsContext::SetTextColor(uint) { return 0; }

uint COsContext::SetBkColor(uint) { return 0; }

void COsContext::Quit() { mQuit = true; }

void* rs_crash_handler_signal() { return nullptr; }

void COsContext::SetHardwareMode(NHardwareContext::EMode mode) {
  if (GetHardwareMode() != mode) {
    CheckHardwareMode();
    mHardwareMode = mode;
  }
}

void COsContext::SetPerformanceConfig(NHardwareContext::EMode mode,
                                      NHardwareContext::EPerformanceConfig config) {
  static const int skBoost[] = {
      nn::oe::PerformanceConfiguration_Boost,
      nn::oe::PerformanceConfiguration_GraphicsLow,
      nn::oe::PerformanceConfiguration_Normal,
      nn::oe::PerformanceConfiguration_Boost,
  };
  static const int skNormal[] = {
      nn::oe::PerformanceConfiguration_Normal,
      nn::oe::PerformanceConfiguration_GraphicsLow,
      nn::oe::PerformanceConfiguration_Normal,
      nn::oe::PerformanceConfiguration_Normal,
  };

  switch (mode) {
  case NHardwareContext::kM_Handheld: {
    const int configuration = skNormal[config];
    if (configuration != sNormalConfiguration) {
      nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode_Normal, configuration);
      sNormalConfiguration = configuration;
      CheckHardwareMode();
    }
    break;
  }
  case NHardwareContext::kM_Console: {
    const int configuration = skBoost[config];
    if (configuration != sBoostConfiguration) {
      nn::oe::SetPerformanceConfiguration(nn::oe::PerformanceMode_Boost, configuration);
      sBoostConfiguration = configuration;
      CheckHardwareMode();
    }
    break;
  }
  }
}

NHardwareContext::SClockRates COsContext::GetHardwareClockRates() const {
  if (sConfiguration.valid()) {
    switch (*sConfiguration) {
    case nn::oe::PerformanceConfiguration_Boost:
      return NHardwareContext::SClockRates(1020, 768, 1600);
    case nn::oe::PerformanceConfiguration_Normal:
      return NHardwareContext::SClockRates(1020, 384, 1331);
    case nn::oe::PerformanceConfiguration_GraphicsLow:
      return NHardwareContext::SClockRates(1020, 307, 1331);
    }
  }
  return NHardwareContext::SClockRates(1, 1, 1);
}

CUser& COsContext::User() {
  if (mUser == nullptr) {
    mUser = NEW CUser(CUser::GetDefaultSelectionMode());
  }
  return *mUser;
}

NHardwareContext::SHardwareCode COsContext::GetHardwareCode() const {
  return NHardwareContext::SHardwareCode(
      mHardwareMode == NHardwareContext::kM_Console ? 'C' : 'H',
      *sPerformanceMode == nn::oe::PerformanceMode_Normal ? 'N' : 'B');
}
