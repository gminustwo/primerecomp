#include "MetroidPrime/HUD/CHudEnergyInterfaceGenericMP1.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CAuiMeter.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

extern "C" int sprintf(char* buf, const char* format, ...);

struct SHudEnergyInterfaceGenericMP1Check {
  CHECK_OFFSETOF(CHudEnergyInterfaceGenericMP1, mShownEnergy, 0x1c);
  CHECK_OFFSETOF(CHudEnergyInterfaceGenericMP1, mBaseWidget, 0x28);
};

static const int kMaxEnergyTanks = 14;
static const float kTesselations[] = {0.2f, 0.2f, 0.1f, 0.2f, 1.0f};

static inline const char* energy_low_string(bool low) {
  if (!low) {
    return nullptr;
  }
  return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_EnergyLow"
                                                         : "[6A403A19]_EnergyLow";
}

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha() * alpha);
}

CHudEnergyInterfaceGenericMP1::CHudEnergyInterfaceGenericMP1(CGuiFrame& frame, float energy,
                                                             int totalTanks, int filledTanks,
                                                             bool energyLow, NHudMP1::EHud hud)
: mHud(hud)
, mWarningBaseAlpha(1.0f)
, mWarningAlpha(0.0f)
, mFlashMagnitude(0.0f)
, mTankEnergy(energy)
, mTotalEnergyTanks(totalTanks)
, mFilledEnergyTanks(filledTanks)
, mShownEnergy(0.0f)
, mIsVisibleDebug(true)
, mIsVisibleGame(true)
, mNeedsUpdate(true)
, mEnergyLow(energyLow)
, mBaseWidget(nullptr)
, mEnergyDigits(nullptr)
, mEnergyTanks(nullptr)
, mEnergyWarning(nullptr)
, mEnergyBar(nullptr)
, mBarModel(nullptr) {
  mBaseWidget = frame.FindWidget("basewidget_energystuff");
  mEnergyDigits = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_energydigits"));
  mEnergyTanks = static_cast< CAuiMeter* >(frame.FindWidget("meter_energytanks"));
  mEnergyWarning = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_energywarning"));
  mEnergyBar = static_cast< CAuiEnergyBarT01* >(frame.FindWidget("energybart01_energybar"));
  mBarModel = frame.FindWidget("model_bar");

  const CTweakGuiColorsMP1::SPerVisorColors& colors = gpTweakGuiColors->GetVisorColors(mHud);
  mEnergyBar->SetTesselation(kTesselations[mHud]);
  mEnergyDigits->TextSupport().SetFontColor(colors.mEnergyDigitsFont);
  mEnergyDigits->TextSupport().SetOutlineColor(colors.mEnergyDigitsOutline);
  mEnergyBar->SetMaxEnergy(CPlayerStateMP1::GetBaseHealthCapacity());
  mEnergyBar->SetCurrEnergy(mTankEnergy, CAuiEnergyBarT01::kLD_Instant);
  mEnergyBar->SetFillShadowEmptyColors(colors.mEnergyBarFilled, colors.mEnergyBarShadow,
                                       colors.mEnergyBarEmpty);
  mEnergyBar->SetFilledDrainSpeed(gpTweakGui->GetEnergyBarFilledSpeed());
  mEnergyBar->SetShadowDrainSpeed(gpTweakGui->GetEnergyBarShadowSpeed());
  mEnergyBar->SetShadowDrainDelay(gpTweakGui->GetEnergyBarDrainDelay());
  mEnergyBar->SetIsAlwaysResetTimer(gpTweakGui->GetEnergyBarAlwaysResetDelay());
  if (mEnergyWarning != nullptr) {
    mEnergyWarning->TextSupport().SetFontColor(gpTweakGuiColors->GetEnergyWarningFont());
    mEnergyWarning->TextSupport().SetOutlineColor(gpTweakGuiColors->GetEnergyWarningOutline());
    mEnergyWarning->TextSupport().SetTextByStringId(energy_low_string(mEnergyLow), false,
                                                    CGuiTextSupport::EForceRefresh(0));
  }
  SetTankColors(colors.mEnergyTankFilled, colors.mEnergyTankEmpty);
}

CHudEnergyInterfaceGenericMP1::~CHudEnergyInterfaceGenericMP1() {}

inline void CHudEnergyInterfaceGenericMP1::SetTankColors(const CColor4f& filled,
                                                         const CColor4f& empty) {
  for (int i = 0; i < kMaxEnergyTanks; ++i) {
    const CGuiGroup* tank = static_cast< CGuiGroup* >(mEnergyTanks->GetWorkerWidget(i));
    CGuiWidget* workers[2] = {tank->GetWorkerWidget(0), tank->GetWorkerWidget(1)};
    if (workers[0] != nullptr) {
      workers[0]->SetColor(filled);
    }
    if (workers[1] != nullptr) {
      workers[1]->SetColor(empty);
    }
  }
}

void CHudEnergyInterfaceGenericMP1::SetWarningOffsetEnabled(bool enabled) {}

void CHudEnergyInterfaceGenericMP1::SetWarningBaseAlpha(float alpha) { mWarningBaseAlpha = alpha; }

void CHudEnergyInterfaceGenericMP1::SetCurrEnergy(float energy, bool wrapped, bool instant) {
  mTankEnergy = energy;
  mEnergyBar->SetCurrEnergy(energy, instant   ? CAuiEnergyBarT01::kLD_Instant
                                    : wrapped ? CAuiEnergyBarT01::kLD_Wrapped
                                              : CAuiEnergyBarT01::kLD_Normal);
}

void CHudEnergyInterfaceGenericMP1::SetNumTotalEnergyTanks(int tanks) {
  mTotalEnergyTanks = tanks;
  mEnergyTanks->SetCapacity(tanks);
}

void CHudEnergyInterfaceGenericMP1::SetNumFilledEnergyTanks(int tanks) {
  mFilledEnergyTanks = tanks;
  mEnergyTanks->SetCurrValue(tanks);
}

void CHudEnergyInterfaceGenericMP1::SetFlashMagnitude(float magnitude) {
  mFlashMagnitude = CMath::Clamp(0.0f, magnitude, 1.0f);
}

void CHudEnergyInterfaceGenericMP1::SetIsEnergyLow(bool low) {
  if (mEnergyLow == low) {
    return;
  }
  if (mEnergyWarning != nullptr) {
    mEnergyWarning->TextSupport().SetTextByStringId(energy_low_string(low), false,
                                                    CGuiTextSupport::EForceRefresh(0));
  }
  if (low) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_warning_02_oneshot, 0x7f, 0x40,
                                          true, 0x7f, false, 0);
  }
  mEnergyLow = low;
}

void CHudEnergyInterfaceGenericMP1::SetIsVisibleDebug(bool visible) {
  mIsVisibleDebug = visible;
  UpdateVisibility();
}

void CHudEnergyInterfaceGenericMP1::UpdateVisibility() {
  const bool visible = mIsVisibleDebug && mIsVisibleGame;
  mEnergyDigits->SetVisibility(visible, NGuiUtils::kTM_Children);
  mEnergyTanks->SetVisibility(visible, NGuiUtils::kTM_Children);
  mEnergyBar->SetVisibility(visible, NGuiUtils::kTM_Children);
  if (mEnergyWarning != nullptr) {
    mEnergyWarning->SetVisibility(visible, NGuiUtils::kTM_Children);
  }
}

void CHudEnergyInterfaceGenericMP1::SetIsVisibleGame(bool visible) {
  mIsVisibleGame = visible;
  UpdateVisibility();
}

void CHudEnergyInterfaceGenericMP1::Update(float dt, float energyLowPulse, float alpha) {
  mBaseWidget->SetColor(CColor4f(1.0f, 1.0f, 1.0f, gpGameState->GetGameOptions().GetHudAlphaF()));
  if (mEnergyWarning != nullptr) {
    if (mEnergyLow) {
      mWarningAlpha = CMath::NeonMin(mWarningAlpha + 2.0f * dt, 1.0f);
    } else {
      mWarningAlpha = CMath::NeonMax(mWarningAlpha - 2.0f * dt, 0.0f);
    }
    mEnergyWarning->SetColor(
        CColor4f(1.0f, 1.0f, 1.0f, mWarningAlpha * energyLowPulse * mWarningBaseAlpha * alpha));
    mEnergyWarning->SetIsVisible(mEnergyWarning->GetModifiedColor().GetAlpha() > 0.0f);
  }

  const float energy = mEnergyBar->GetLaggedEnergy();
  if (mNeedsUpdate || energy != mShownEnergy) {
    mNeedsUpdate = false;
    mShownEnergy = energy;
    char digits[16];
    sprintf(digits, "%02d", int(fmodf(energy, CPlayerStateMP1::GetEnergyTankCapacity())));
    mEnergyDigits->TextSupport().SetText(CStringExtras::ConvertToU16String(digits), nullptr, false,
                                         CGuiTextSupport::EForceRefresh(0));
  }

  const CTweakGuiColorsMP1::SPerVisorColors& colors = gpTweakGuiColors->GetVisorColors(mHud);
  const CColor4f barEmpty = colors.mEnergyBarEmpty;
  const CColor4f barFilled = colors.mEnergyBarFilled;
  const CColor4f barShadow = colors.mEnergyBarShadow;
  const CColor4f lowEmpty = gpTweakGuiColors->GetEnergyBarEmptyLowEnergy();
  const CColor4f lowFilled = gpTweakGuiColors->GetEnergyBarFilledLowEnergy();
  const CColor4f lowShadow = gpTweakGuiColors->GetEnergyBarShadowLowEnergy();
  const CColor4f empty = mEnergyLow ? lowEmpty : barEmpty;
  const CColor4f normalFilled = mEnergyLow ? lowFilled : barFilled;
  const CColor4f shadow = mEnergyLow ? lowShadow : barShadow;
  CColor4f filled =
      CColor4f::Lerp(normalFilled, gpTweakGuiColors->GetEnergyBarFlashColor(), mFlashMagnitude);
  if (mEnergyLow) {
    filled = CColor4f::Lerp(filled, CColor4f(1.0f, 0.8f, 0.4f, 1.0f), energyLowPulse);
  }
  mEnergyBar->SetFillShadowEmptyColors(with_alpha(filled, alpha), with_alpha(shadow, alpha),
                                       with_alpha(empty, alpha));
  if (mBarModel != nullptr) {
    mBarModel->SetColor(CColor4f(1.0f, 1.0f, 1.0f, alpha));
  }
  mEnergyTanks->SetColor(
      with_alpha(gpTweakGuiColors->GetEnergyTanksColor(), mEnergyLow ? 0.0f : alpha));
  mEnergyDigits->SetColor(with_alpha(gpTweakGuiColors->GetHudFrameColor(), alpha));
  if (mEnergyWarning != nullptr) {
    mEnergyWarning->TextSupport().SetFontColor(
        with_alpha(gpTweakGuiColors->GetEnergyWarningFont(), alpha));
    mEnergyWarning->TextSupport().SetOutlineColor(
        with_alpha(gpTweakGuiColors->GetEnergyWarningOutline(), alpha));
  }
  SetTankColors(with_alpha(colors.mEnergyTankFilled, alpha),
                with_alpha(colors.mEnergyTankEmpty, alpha));
}

void CHudEnergyInterfaceGenericMP1::ReinitializeStrings() {
  if (mEnergyWarning != nullptr) {
    mEnergyWarning->TextSupport().SetTextByStringId(energy_low_string(mEnergyLow), false,
                                                    CGuiTextSupport::EForceRefresh(0));
  }
}
