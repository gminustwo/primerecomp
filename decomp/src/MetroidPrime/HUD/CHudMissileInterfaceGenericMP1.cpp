#include "MetroidPrime/HUD/CHudMissileInterfaceGenericMP1.hpp"

#include "GuiSys/CAuiEnergyBarT01.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

extern "C" int sprintf(char* buf, const char* format, ...);

static const float kIconTranslateRanges[] = {6.05f, 0.0f, 0.0f, 8.4f};

static inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha * color.GetAlpha());
}

CHudMissileInterfaceGenericMP1::CHudMissileInterfaceGenericMP1(CGuiFrame& frame, int capacity,
                                                               int missiles, float chargeFactor,
                                                               bool active, NHudMP1::EHud hud,
                                                               const CStateManager& mgr)
: mHud(hud)
, mCapacity(capacity)
, mMissiles(missiles)
, mArrowTimer(0.0f)
, mMissileIconXf(CTransform4f::skIdentity)
, mWarningAlpha(0.0f)
, mMissileWarning(kMW_None)
, mWarningPulse(0.0f)
, mChargeBeamFactor(chargeFactor)
, mIconAltDeplete(0.0f)
, mIconIncrement(0.0f)
, mMissilesActive(active)
, mIsVisibleDebug(true)
, mIsVisibleGame(true)
, mHasArrows(false)
, mIconMoves(false)
, mBaseWidget(nullptr)
, mMissileDigits(nullptr)
, mCapacityDigits(nullptr)
, mMissileBar(nullptr)
, mWarning(nullptr)
, mArrowUp(nullptr)
, mArrowDown(nullptr)
, mMissileIcon(nullptr) {
  mBaseWidget = frame.FindWidget(rstl::string_l("basewidget_missileicon"));
  mMissileDigits = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_missiledigits"));
  mCapacityDigits = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_missiledigits1"));
  mMissileBar = static_cast< CAuiEnergyBarT01* >(frame.FindWidget("energybart01_missilebar"));
  mWarning = static_cast< CGuiTextPane* >(frame.FindWidget("textpane_missilewarning"));
  mArrowUp = static_cast< CGuiModel* >(frame.FindWidget(rstl::string_l("model_missilearrowup")));
  mArrowDown =
      static_cast< CGuiModel* >(frame.FindWidget(rstl::string_l("model_missilearrowdown")));
  mMissileIcon = frame.FindWidget(rstl::string_l("basewidget_missileicon"));
  mHasArrows = mArrowUp != nullptr && mArrowDown != nullptr;
  mIconMoves = hud != NHudMP1::kHT_XRay;
  mMissileIconXf = mMissileIcon->GetO2PTransform();
  mMissileDigits->TextSupport().SetFontColor(gpTweakGuiColors->GetMissileDigitsFont());
  mMissileDigits->TextSupport().SetOutlineColor(gpTweakGuiColors->GetMissileDigitsOutline());
  mMissileDigits->SetIsAlwaysDepthRead(false);
  mCapacityDigits->TextSupport().SetFontColor(gpTweakGuiColors->GetMissileDigitsFont());
  mCapacityDigits->TextSupport().SetOutlineColor(gpTweakGuiColors->GetMissileDigitsOutline());
  mCapacityDigits->SetIsAlwaysDepthRead(false);
  mMissileIcon->SetColor(gpTweakGuiColors->GetMissileIconColorInactive());
  mMissileBar->SetFillShadowEmptyColors(gpTweakGuiColors->GetMissileBarFilled(),
                                        gpTweakGuiColors->GetMissileBarShadow(),
                                        gpTweakGuiColors->GetMissileBarEmpty());
  mMissileBar->SetTesselation(hud == NHudMP1::kHT_Combat ? 1.0f : 0.1f);
  mMissileBar->SetMaxEnergy(5.0f);
  mMissileBar->SetFilledDrainSpeed(gpTweakGui->GetEnergyBarFilledSpeed());
  mMissileBar->SetShadowDrainSpeed(gpTweakGui->GetEnergyBarShadowSpeed());
  mMissileBar->SetShadowDrainDelay(gpTweakGui->GetEnergyBarDrainDelay());
  mMissileBar->SetIsAlwaysResetTimer(true);
  if (mWarning != nullptr) {
    mWarning->TextSupport().SetFontColor(gpTweakGuiColors->GetMissileWarningFont());
    mWarning->TextSupport().SetOutlineColor(gpTweakGuiColors->GetMissileWarningOutline());
  }
  SetNumMissiles(mMissiles, mgr);
  mMissileWarning = GetDesiredMissileWarning();
}

void CHudMissileInterfaceGenericMP1::SetNumMissiles(int missiles, const CStateManager& mgr) {
  char digits[20];
  sprintf(digits, "%03d", CMath::Clamp(0, missiles, 999));
  mMissileDigits->TextSupport().SetText(CStringExtras::ConvertToU16String(digits), nullptr, false,
                                        CGuiTextSupport::EForceRefresh(0));
  sprintf(digits, "%03d", CMath::Clamp(0, mCapacity, 999));
  mCapacityDigits->TextSupport().SetText(CStringExtras::ConvertToU16String(digits), nullptr, false,
                                         CGuiTextSupport::EForceRefresh(0));
  if (mMissiles < missiles) {
    mArrowTimer = gpTweakGui->GetMissileArrowVisTime();
    mIconIncrement = -__FLT_EPSILON__;
  } else if (mMissiles > missiles) {
    mArrowTimer = -gpTweakGui->GetMissileArrowVisTime();
  }
  const int cost = GameLogicMP1(mgr).GetPlayerState()->GetComboMinimumFuelAmount();
  if (cost + missiles <= mMissiles) {
    mIconAltDeplete = 1.0f;
  }
  mMissiles = missiles;
}

CHudMissileInterfaceGenericMP1::EMissileWarning
CHudMissileInterfaceGenericMP1::GetDesiredMissileWarning() const {
  if (mMissileBar->GetActualEnergy() == 0.0f) {
    return kMW_Depleted;
  }
  return mMissileBar->GetActualFraction() < gpTweakGui->GetMissileWarningFraction() ? kMW_Low
                                                                                    : kMW_None;
}

CHudMissileInterfaceGenericMP1::~CHudMissileInterfaceGenericMP1() {}

void CHudMissileInterfaceGenericMP1::SetMissileCapacity(int capacity) { mCapacity = capacity; }

void CHudMissileInterfaceGenericMP1::SetChargeBeamFactor(float factor) {
  mChargeBeamFactor = factor;
}

void CHudMissileInterfaceGenericMP1::SetIsMissilesActive(bool active) { mMissilesActive = active; }

void CHudMissileInterfaceGenericMP1::SetIsVisibleDebug(bool visible, const CStateManager& mgr) {
  mIsVisibleDebug = visible;
  UpdateVisibility(mgr);
}

void CHudMissileInterfaceGenericMP1::UpdateVisibility(const CStateManager& mgr) {
  const bool visible = mIsVisibleDebug && mIsVisibleGame;
  mBaseWidget->SetVisibility(visible, NGuiUtils::kTM_Children);
  mMissileBar->SetVisibility(visible, NGuiUtils::kTM_Children);
  if (visible) {
    Update(0.0f, mgr);
  }
}

void CHudMissileInterfaceGenericMP1::SetIsVisibleGame(bool visible, const CStateManager& mgr) {
  mIsVisibleGame = visible;
  UpdateVisibility(mgr);
}

void CHudMissileInterfaceGenericMP1::Update(float dt, const CStateManager& mgr) {
  const CPlayerStateMP1& playerState = *GameLogicMP1(mgr).GetPlayerState();
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  mBaseWidget->SetIsVisible(mCapacity > 0);
  if (mIconIncrement < 0.0f) {
    mIconIncrement -= 3.0f * dt;
    if (mIconIncrement <= -1.0f) {
      mIconIncrement = 1.0f;
    }
  } else if (mIconIncrement > 0.0f) {
    mIconIncrement = CMath::NeonMax(mIconIncrement - dt, 0.0f);
  }
  const float flash = __builtin_fabsf(mIconIncrement);
  const CColor4f addColor = CColor4f::Modulate(CColor4f(flash, flash, flash, flash),
                                               gpTweakGuiColors->GetMissileIconColorActive());
  if (mIconAltDeplete > 0.0f) {
    const CColor4f color = CColor4f::Lerp(gpTweakGuiColors->GetMissileIconColorInactive(),
                                          gpTweakGuiColors->GetMissileIconColorDepleteAlt(),
                                          mIconAltDeplete);
    mMissileIcon->SetColor(CColor4f::Add(color, addColor));
  } else if (mChargeBeamFactor > 0.0f) {
    const float fullTime = player.GetPlayerGun()->GetChargeFullTime();
    const float factor =
        fullTime > 0.0f ? CMath::NeonMin(mChargeBeamFactor / fullTime, 1.0f) : 1.0f;
    const CColor4f& charged = mMissiles >= playerState.GetComboMinimumFuelAmount()
                                  ? gpTweakGuiColors->GetMissileIconColorChargedCanAlt()
                                  : gpTweakGuiColors->GetMissileIconColorChargedNoAlt();
    const CColor4f color =
        CColor4f::Lerp(gpTweakGuiColors->GetMissileIconColorInactive(), charged, factor);
    mMissileIcon->SetColor(CColor4f::Add(color, addColor));
  } else if (mMissilesActive) {
    mMissileIcon->SetColor(
        CColor4f::Add(gpTweakGuiColors->GetMissileIconColorActive(), addColor));
  } else {
    mMissileIcon->SetColor(
        CColor4f::Add(gpTweakGuiColors->GetMissileIconColorInactive(), addColor));
  }
  mIconAltDeplete = CMath::NeonMax(mIconAltDeplete - dt, 0.0f);
  mMissileBar->SetMaxEnergy(rstl::max_val(1, mCapacity));
  mMissileBar->SetCurrEnergy(mMissiles, CAuiEnergyBarT01::kLD_Normal);
  if (mIconMoves) {
    const float offset = kIconTranslateRanges[mHud] * float(mMissiles) / float(mCapacity);
    mMissileIcon->SetO2PTransform(mMissileIconXf *
                                  CTransform4f::Translate(CVector3f(0.0f, offset, -0.0f)));
  }
  if (mHasArrows) {
    const CColor4f& activeColor = gpTweakGuiColors->GetMissileIconColorActive();
    if (mArrowTimer > 0.0f) {
      mArrowTimer = CMath::NeonMax(mArrowTimer - dt, 0.0f);
      const float alpha = mArrowTimer / gpTweakGui->GetMissileArrowVisTime();
      mArrowUp->SetIsVisible(true);
      mArrowUp->SetColor(with_alpha(activeColor, alpha));
      mArrowDown->SetIsVisible(false);
    } else if (mArrowTimer < 0.0f) {
      mArrowTimer = CMath::NeonMin(mArrowTimer + dt, 0.0f);
      const float alpha = -mArrowTimer / gpTweakGui->GetMissileArrowVisTime();
      mArrowDown->SetIsVisible(true);
      mArrowDown->SetColor(with_alpha(activeColor, alpha));
      mArrowUp->SetIsVisible(false);
    } else {
      mArrowUp->SetIsVisible(false);
      mArrowDown->SetIsVisible(false);
    }
  }
  if (mWarning != nullptr) {
    const EMissileWarning warning = GetDesiredMissileWarning();
    if (warning != mMissileWarning) {
      mWarning->TextSupport().SetTextByStringId(BuildWarningStringId(warning), false,
                                                CGuiTextSupport::EForceRefresh(0));
      if ((warning == kMW_Low && mMissileWarning == kMW_None) || warning == kMW_Depleted) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_warning_01_oneshot, 0x7f,
                                              0x40, true, 0x7f, false, 0);
        mWarningPulse = gpTweakGui->GetMissileWarningPulseTime();
      }
      mMissileWarning = warning;
    }
    mWarningPulse = CMath::NeonMax(mWarningPulse - dt, 0.0f);
    const float warningPulse = CMath::NeonMin(mWarningPulse, 1.0f);
    if (mMissileWarning != kMW_None) {
      mWarningAlpha = CMath::NeonMin(mWarningAlpha + 2.0f * dt, 1.0f);
    } else {
      mWarningAlpha = CMath::NeonMax(mWarningAlpha - 2.0f * dt, 0.0f);
    }
    const float pulse = __builtin_fabsf(fmodf(NRenderUtilMPT::GetSecondsMod900(), 0.5f));
    const float alpha = warningPulse * (mWarningAlpha * ((pulse < 0.25f ? pulse : 0.5f - pulse) * 4.0f));
    mWarning->SetColor(CColor4f(1.0f, 1.0f, 1.0f, alpha));
    mWarning->SetIsVisible(mWarning->GetModifiedColor().GetAlpha() > 0.0f);
  }
}

const char* CHudMissileInterfaceGenericMP1::BuildWarningStringId(EMissileWarning warning) const {
  switch (warning) {
  case kMW_Low:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_MissileWarning"
                                                           : "[6A403A19]_MissileWarning";
  case kMW_Depleted:
    return gpGameState->GetGameOptions().GetIsEnglishHud() ? "[0B6267A0]_MissileDepleted"
                                                           : "[6A403A19]_MissileDepleted";
  default:
    return nullptr;
  }
}

void CHudMissileInterfaceGenericMP1::ReinitializeStrings() {
  mWarning->TextSupport().SetTextByStringId(BuildWarningStringId(mMissileWarning), false,
                                            CGuiTextSupport::EForceRefresh(0));
}
