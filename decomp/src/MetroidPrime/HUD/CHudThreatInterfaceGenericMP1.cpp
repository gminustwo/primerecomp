#include "MetroidPrime/HUD/CHudThreatInterfaceGenericMP1.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

extern "C" int sprintf(char* buf, const char* format, ...);

static const float kIconTranslateRanges[] = {6.05f, 0.0f, 0.0f, 8.4f};

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha * color.GetAlpha());
}

CHudThreatInterfaceGenericMP1::CHudThreatInterfaceGenericMP1(CGuiFrame& frame, float distance,
                                                             NHudMP1::EHud hud)
: mHud(hud)
, mDamagePulseTimer(0.0f)
, mDamagePulse(0.0f)
, mThreatDistance(distance)
, mArrowTimer(0.0f)
, mThreatIconXf(CTransform4f::skIdentity)
, mWarningAlpha(0.0f)
, mThreatWarning(kTW_None)
, mWarningColorLerp(0.0f)
, mIsVisibleDebug(true)
, mIsVisibleGame(true)
, mHasArrows(false)
, mIconMoves(false)
, mBaseWidget(nullptr)
, mThreatIcon(nullptr)
, mArrowUp(nullptr)
, mArrowDown(nullptr)
, mWarning(nullptr)
, mThreatBar(nullptr)
, mThreatDigits(nullptr) {
  mBaseWidget = frame.FindWidget("basewidget_threatstuff");
  mThreatIcon = frame.FindWidget("basewidget_threaticon");
  mArrowUp = static_cast< CGuiModel* >(frame.FindWidget("model_threatarrowup"));
  mArrowDown = static_cast< CGuiModel* >(frame.FindWidget("model_threatarrowdown"));
  mWarning = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_threatwarning"));
  mThreatBar = static_cast< CAuiEnergyBarT01* >(frame.FindWidget("energybart01_threatbar"));
  mThreatDigits = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_threatdigits"));
  if (mThreatDigits != nullptr) {
    mThreatDigits->TextSupport().SetFontColor(gpTweakGuiColors->GetThreatDigitsFont());
    mThreatDigits->TextSupport().SetOutlineColor(gpTweakGuiColors->GetThreatDigitsOutline());
  }
  mHasArrows = mArrowUp != nullptr && mArrowDown != nullptr;
  mIconMoves = hud != NHudMP1::kHT_XRay;
  mThreatIcon->SetColor(gpTweakGuiColors->GetThreatIconColor());
  mThreatIconXf = mThreatIcon->GetO2PTransform();
  mThreatBar->SetFillShadowEmptyColors(gpTweakGuiColors->GetThreatBarFilled(),
                                       gpTweakGuiColors->GetThreatBarShadow(),
                                       gpTweakGuiColors->GetThreatBarEmpty());
  mThreatBar->SetTesselation(hud == NHudMP1::kHT_Combat ? 1.0f : 0.1f);
  mThreatBar->SetMaxEnergy(gpTweakGui->GetThreatRange());
  mThreatBar->SetFilledDrainSpeed(9999.0f);
  mThreatBar->SetShadowDrainSpeed(9999.0f);
  mThreatBar->SetShadowDrainDelay(0.0f);
  mThreatBar->SetIsAlwaysResetTimer(false);
  if (mWarning != nullptr) {
    mWarning->TextSupport().SetFontColor(gpTweakGuiColors->GetThreatWarningFont());
    mWarning->TextSupport().SetOutlineColor(gpTweakGuiColors->GetThreatWarningOutline());
  }
}

CHudThreatInterfaceGenericMP1::~CHudThreatInterfaceGenericMP1() {}

void CHudThreatInterfaceGenericMP1::SetThreatDistance(float distance) {
  mThreatDistance = distance;
}

void CHudThreatInterfaceGenericMP1::SetIsVisibleDebug(bool visible) {
  mIsVisibleDebug = visible;
  UpdateVisibility();
}

void CHudThreatInterfaceGenericMP1::UpdateVisibility() {
  const bool visible = mIsVisibleDebug && mIsVisibleGame;
  mBaseWidget->SetVisibility(visible, NGuiUtils::kTM_Children);
  if (visible) {
    Update(0.0f);
  }
}

void CHudThreatInterfaceGenericMP1::SetIsVisibleGame(bool visible) {
  mIsVisibleGame = visible;
  UpdateVisibility();
}

void CHudThreatInterfaceGenericMP1::Update(float dt) {
  const CColor4f warningColor =
      CColor4f::Lerp(gpTweakGuiColors->GetThreatIconColor(),
                     gpTweakGuiColors->GetThreatIconWarningColor(), mWarningColorLerp);
  const float range = gpTweakGui->GetThreatRange();
  const float oldDistance = range - mThreatBar->GetActualEnergy();
  if (mThreatDigits != nullptr) {
    if (mThreatDistance < range) {
      mThreatDigits->SetIsVisible(true);
      char digits[16];
      sprintf(digits, "%01.1f", CMath::NeonMax(mThreatDistance, 0.0f));
      mThreatDigits->TextSupport().SetText(CStringExtras::ConvertToU16String(digits), nullptr,
                                           false, CGuiTextSupport::EForceRefresh(0));
    } else {
      mThreatDigits->SetIsVisible(false);
    }
  }
  if (mHasArrows) {
    if (mArrowTimer > 0.0f) {
      mArrowTimer = CMath::NeonMax(mArrowTimer - dt, 0.0f);
      const float alpha = mArrowTimer / gpTweakGui->GetMissileArrowVisTime();
      mArrowUp->SetIsVisible(true);
      mArrowUp->SetColor(with_alpha(warningColor, alpha));
      mArrowDown->SetIsVisible(false);
    } else if (mArrowTimer < 0.0f) {
      mArrowTimer = CMath::NeonMin(mArrowTimer + dt, 0.0f);
      const float alpha = -mArrowTimer / gpTweakGui->GetMissileArrowVisTime();
      mArrowDown->SetIsVisible(true);
      mArrowDown->SetColor(with_alpha(warningColor, alpha));
      mArrowUp->SetIsVisible(false);
    } else {
      mArrowUp->SetIsVisible(false);
      mArrowDown->SetIsVisible(false);
    }
  }
  if (mThreatDistance <= range) {
    const float delta = mThreatDistance - oldDistance;
    if (delta < -0.01f) {
      mArrowTimer = gpTweakGui->GetMissileArrowVisTime();
    } else if (delta > 0.01f) {
      mArrowTimer = -gpTweakGui->GetMissileArrowVisTime();
    }
  } else {
    mArrowTimer = 0.0f;
  }
  if (mThreatDistance <= range) {
    mThreatBar->SetCurrEnergy(mThreatBar->GetMaxEnergy() - mThreatDistance,
                              CAuiEnergyBarT01::kLD_Normal);
    mThreatIcon->SetColor(warningColor);
  } else {
    mThreatBar->SetCurrEnergy(0.0f, CAuiEnergyBarT01::kLD_Normal);
    mThreatIcon->SetColor(gpTweakGuiColors->GetThreatIconSafeColor());
  }
  mThreatBar->SetFillColor(warningColor);
  if (mIconMoves) {
    const float offset =
        kIconTranslateRanges[mHud] * CMath::NeonMax(range - mThreatDistance, 0.0f) / range;
    mThreatIcon->SetO2PTransform(mThreatIconXf *
                                 CTransform4f::Translate(CVector3f(0.0f, offset, -0.0f)));
  }
  if (mWarning != nullptr) {
    mWarning->SetIsVisible(mThreatBar->GetActualFraction() >
                           gpTweakGui->GetThreatWarningFraction());
    EThreatWarning warning;
    if (mThreatBar->GetActualEnergy() == range) {
      warning = kTW_Damage;
    } else {
      warning = mThreatBar->GetActualFraction() > gpTweakGui->GetThreatWarningFraction()
                    ? kTW_Proximity
                    : kTW_None;
    }
    if (warning != mThreatWarning) {
      mWarning->TextSupport().SetTextByStringId(BuildWarningStringId(warning), false,
                                                CGuiTextSupport::EForceRefresh(0));
      if (warning == kTW_Proximity && mThreatWarning == kTW_None) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_warning_00_oneshot, 0x7f,
                                              0x40, true, 0x7f, false, 0);
      } else if (warning == kTW_Damage) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_damage_00_oneshot, 0x7f,
                                              0x40, true, 0x7f, false, 0);
      }
      mThreatWarning = warning;
    }
  }

  const float oldPulseTimer = mDamagePulseTimer;
  mDamagePulseTimer = fmodf(mDamagePulseTimer + dt, 0.5f);
  mDamagePulse =
      (mDamagePulseTimer < 0.25f ? mDamagePulseTimer : 0.5f - mDamagePulseTimer) / 0.25f;
  if (mDamagePulseTimer < oldPulseTimer && mThreatWarning == kTW_Damage) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_damage_00_oneshot, 0x7f, 0x40,
                                          true, 0x7f, false, 0);
  }
  if (mWarning != nullptr) {
    if (mThreatWarning != kTW_None) {
      mWarningAlpha = CMath::NeonMin(mWarningAlpha + 2.0f * dt, 1.0f);
    } else {
      mWarningAlpha = CMath::NeonMax(mWarningAlpha - 2.0f * dt, 0.0f);
    }
    mWarning->SetColor(CColor4f(1.0f, 1.0f, 1.0f, mWarningAlpha * mDamagePulse));
    mWarning->SetIsVisible(mWarning->GetModifiedColor().GetAlpha() > 0.0f);
  }
  if (mThreatWarning == kTW_Damage) {
    mWarningColorLerp = CMath::NeonMin(mWarningColorLerp + 2.0f * dt, 1.0f);
  } else {
    mWarningColorLerp = CMath::NeonMax(mWarningColorLerp - 2.0f * dt, 0.0f);
  }
}

const char* CHudThreatInterfaceGenericMP1::BuildWarningStringId(EThreatWarning warning) const {
  switch (warning) {
  case kTW_Proximity:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_ThreatProximity"
                                                           : "[6A403A19]_ThreatProximity";
  case kTW_Damage:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_ThreatDamage"
                                                           : "[6A403A19]_ThreatDamage";
  default:
    return nullptr;
  }
}

void CHudThreatInterfaceGenericMP1::ReinitializeStrings() {
  mWarning->TextSupport().SetTextByStringId(BuildWarningStringId(mThreatWarning), false,
                                            CGuiTextSupport::EForceRefresh(0));
}
