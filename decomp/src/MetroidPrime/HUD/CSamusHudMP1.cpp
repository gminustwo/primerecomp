#include "MetroidPrime/HUD/CSamusHudMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "Collision/CMaterialListMP1.hpp"
#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/CBasics.hpp"
#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CVisorEffectManagerMP1.hpp"
#include "MetroidPrime/Cameras/CAnimatedCameraMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CCinematicCameraMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/HUD/CHUDVisorEffectData.hpp"
#include "MetroidPrime/HUD/CHudDecoInterfaceMP1.hpp"
#include "MetroidPrime/HUD/CHudFreeLookInterfaceGenericMP1.hpp"
#include "MetroidPrime/HUD/CHudFreeLookInterfaceXRayMP1.hpp"
#include "MetroidPrime/HUD/NHudMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CFaceplateDecorationMP1.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerCameraBobMP1.hpp"
#include "MetroidPrime/Player/CPlayerEnergyDrainMP1.hpp"
#include "MetroidPrime/Player/CPlayerGunMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptTriggerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"

#include "libm.h"

using NCameraFilterMP1::CCameraFilterPass;

extern "C" int rand();
extern "C" int sprintf(char* buf, const char* format, ...);

static const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

static CSamusHudMP1* sSamusHud;

CSamusHudMP1::CSamusHudMP1(CStateManager& mgr)
: mLoadPhase(kLP_Zero)
, mTargetingManager(mgr)
, mHelmetFrame(gpResourceStore->GetObj("FRME_Helmet"))
, mLoadedHelmetFrame(nullptr)
, mBaseHudFrame(gpResourceStore->GetObj("FRME_BaseHud"))
, mLoadedBaseHudFrame(nullptr)
, mLoadedSelectedHud(nullptr)
, mCurrentState(kHS_None)
, mNextState(kHS_None)
, mSetState(kHS_None)
, mTransitionState(kTS_NotTransitioning)
, mTransitionT(1.f)
, mPreLoadCountdown(0)
, mPlayerHealth(0.f)
, mTotalEnergyTanks(0)
, mMissileAmount(0)
, mMissileCapacity(0)
, mInFreeLook(false)
, mLookControlHeld(false)
, x138_2_(false)
, mLatestFirstPerson(true)
, mEnergyLow(GameLogicMP1(mgr).GetPlayer()->IsEnergyLow(mgr))
, mEnglishHud(gpGameState->GetGameOptions().GetIsEnglishHud())
, x13c_(0.f)
, x140_(0.f)
, mMissileMode(CPlayerGunMP1::kMM_Inactive)
, mVisorBeamMenuAlpha(1.f)
, mCameraDirection(GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform().GetColumn(2))
, mBaseWidgetIdlePosition(CVector3f::skZeroVector)
, mCameraPosition(CVector3f::skZeroVector)
, mHudLag(CQuaternion::sNoRotation)
, mInverseHudLag(CQuaternion::sNoRotation)
, mDamageSound(CAudioHandle::NullHandle())
, mDamageLight(nullptr)
, mDamageTime(0.f)
, mDamageLightPulser(0.f)
, mDamageFilterAmountStart(1.f)
, mDamageFilterAmount(0.f)
, mDamageFilterAmountGain(0.f)
, mTimeSinceDamage(0.f)
, mDamagePracticalsStart(0.f)
, mDamagePracticals(0.f)
, mDamagePracticalsGain(0.f)
, mDamageDirection(CVector3f::skZeroVector)
, mDecoShakeTranslateAmount(0.f)
, mDecoShakeTranslateVelocity(0.f)
, mDecoShakeTranslate(CVector3f::skZeroVector)
, mDecoShakeRotate(CMatrix3f::skIdentity)
, mHudLagShakeRotation(CQuaternion::sNoRotation)
, mDecoShakeAmountStart(0.f)
, mDecoShakeAmount(0.f)
, mDecoShakeAmountGain(0.f)
, x2b4_(0)
, x2b8_(3, CTransform4f::skIdentity)
, mViewportScaleX(1.f)
, mViewportScaleY(1.f)
, mStaticSoundHigh(CAudioHandle::NullHandle())
, mStaticSoundLow(CAudioHandle::NullHandle())
, mStaticInterference(0.f)
, mStaticCycleTimerHigh(0.f)
, mStaticCycleTimerLow(0.f)
, mMemoParms(0.f, false)
, mMemoIndex(0)
, mMessageTime(0.f)
, mMessageDelay(0.f)
, mCounterAlpha(0.f)
, mCounterGlowTime(0.f)
, mCounterGlowModel(nullptr)
, mMessageRunsInCinematics(true)
, mMessageShown(true)
, mLastSfxChars(0.f)
, mMessageTextScale(0.f)
, mFreeLookSound(CAudioHandle::NullHandle())
, mFreeLookDirection(GameLogicMP1(mgr).GetCameraManager()->GetFirstPersonCamera()->GetTransform().GetColumn(2))
, mLookDeltaDot(1.f)
, mFreeLookCycleTimer(0.f)
, mEnergyLowTimer(0.f)
, mEnergyLowPulse(0.f)
, mAButtonPulse(0.f)
, mBasePivot(nullptr)
, mHelmetPivot(nullptr)
, mAutoMapperModel(nullptr)
, mCounterPane(nullptr)
, mMessageWidget(nullptr)
, mMessagePane(nullptr)
, mButtonPane(nullptr)
, mNoButtonFrameModel(nullptr)
, mVideoBands(4, SVideoBand())
, mCameraFovs{}
, mCameraYs{}
, mCameraZs{}
, mHelmetFactor(0.f)
, mRadarCursorAlpha(1.f)
, mMapCursorAlpha(1.f)
, mVisorMenuCursorAlpha(1.f)
, mBeamMenuCursorAlpha(1.f)
, x6c4_(1.f)
, x6c8_(1.f)
, mEnergyCursorAlpha(1.f)
, mLastCursorY(0.f)
, mCombatVisorModel(gpResourceStore->GetObj("CMDL_CombatVisor"))
, mScanVisorModel(gpResourceStore->GetObj("CMDL_ScanVisor"))
, mXRayVisorModel(gpResourceStore->GetObj("CMDL_XRayVisor"))
, mThermalVisorModel(gpResourceStore->GetObj("CMDL_ThermalVisor"))
, x738_(0)
, x760_{-1, 0}
, mMemoPriority(-1) {
  UpdateStateTransition(1.f, mgr);
  sSamusHud = this;
  for (int i = 0; i < 16; ++i) {
    mCameraFovs[i] = 5.f * i + 40.f;
  }
  for (int i = 0; i < 64; ++i) {
    mCameraYs[i] = -0.5f * i;
  }
  for (int i = 0; i < 32; ++i) {
    mCameraZs[i] = 0.5f * i + -8.f;
  }
  mLoadedHelmetFrame = *mHelmetFrame;
  mLoadedBaseHudFrame = *mBaseHudFrame;
  mHelmetInterface.reset(NEW CHudHelmetInterfaceMP1(*mLoadedHelmetFrame));
  mVisorMenu.reset(
      NEW CHudVisorBeamMenuMP1(*mLoadedBaseHudFrame, CHudVisorBeamMenuMP1::kVBM_Visor, BuildPlayerHasVisors(mgr)));
  mBeamMenu.reset(
      NEW CHudVisorBeamMenuMP1(*mLoadedBaseHudFrame, CHudVisorBeamMenuMP1::kVBM_Beam, BuildPlayerHasBeams(mgr)));
  mRadarInterface.reset(NEW CHudRadarInterfaceMP1(*mLoadedBaseHudFrame, mgr));
  InitializeFrameGluePermanent(mgr);
  UpdateEnergy(0.f, mgr, true);
  UpdateMissile(0.f, mgr, true);
  UpdateBallMode(mgr, false);
  mCombatVisorModel.Lock();
  mScanVisorModel.Lock();
  mXRayVisorModel.Lock();
  mThermalVisorModel.Lock();
  if (const CGuiWidget* const effects = mLoadedBaseHudFrame->FindWidget("basewidget_visorFX")) {
    GameLogicMP1(mgr).HUDVisorEffectData()->Initialize(mLoadedBaseHudFrame->GetFrameCamera()->GetProjectionState(),
                                                       mCameraPosition, effects->GetWorldPosition());
  }
}

CSamusHudMP1::~CSamusHudMP1() {
  if (mLoadedHelmetFrame != nullptr) {
    mLoadedHelmetFrame->ReleaseSceneNodeProxies();
  }
  if (mLoadedBaseHudFrame != nullptr) {
    mLoadedBaseHudFrame->ReleaseSceneNodeProxies();
  }
  if (mLoadedSelectedHud != nullptr) {
    mLoadedSelectedHud->ReleaseSceneNodeProxies();
  }
  mDamageSound.Stop();
  mDamageSound.SetNull();
  sSamusHud = nullptr;
}

rstl::reserved_vector< bool, 4 > CSamusHudMP1::BuildPlayerHasVisors(const CStateManager& mgr) const {
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  rstl::reserved_vector< bool, 4 > has;
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_CombatVisor));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_XRayVisor));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_ScanVisor));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_ThermalVisor));
  return has;
}

rstl::reserved_vector< bool, 4 > CSamusHudMP1::BuildPlayerHasBeams(const CStateManager& mgr) const {
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  rstl::reserved_vector< bool, 4 > has;
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_PowerBeam));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_IceBeam));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_WaveBeam));
  has.push_back(state.HasPowerUp(CPlayerStateMP1::kIT_PlasmaBeam));
  return has;
}

void CSamusHudMP1::UpdateEnergy(float dt, const CStateManager& mgr, bool init) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float energy = CMath::NeonMax(CMath::CeilingF(logic.GetPlayerState()->GetHealthInfo().GetHP()), 0.f);
  const int numEnergyTanks = logic.GetPlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_EnergyTanks);
  mEnergyLow = logic.GetPlayer()->IsEnergyLow(mgr);
  if (init || energy != mPlayerHealth || numEnergyTanks != mTotalEnergyTanks) {
    float lastTankEnergy = energy;
    int filledTanks = 0;
    while (lastTankEnergy > CPlayerStateMP1::GetBaseHealthCapacity()) {
      ++filledTanks;
      lastTankEnergy -= CPlayerStateMP1::GetEnergyTankCapacity();
    }
    if (mNextState != kHS_None) {
      if (mEnergyInterface.get() != nullptr) {
        float currentTankEnergy = mPlayerHealth;
        while (currentTankEnergy > CPlayerStateMP1::GetBaseHealthCapacity()) {
          currentTankEnergy -= CPlayerStateMP1::GetEnergyTankCapacity();
        }
        mEnergyInterface->SetCurrEnergy(lastTankEnergy,
                                        (currentTankEnergy > lastTankEnergy) != (mPlayerHealth > energy),
                                        close_enough(energy, 0.f));
      }
      mPlayerHealth = energy;
      if (mEnergyInterface.get() != nullptr) {
        mEnergyInterface->SetNumTotalEnergyTanks(numEnergyTanks);
        mEnergyInterface->SetNumFilledEnergyTanks(filledTanks);
        mEnergyInterface->SetIsEnergyLow(mEnergyLow);
      }
      mTotalEnergyTanks = numEnergyTanks;
    }
  }
  if (mBossEnergyInterface.get() != nullptr) {
    if (const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(logic.GetBossId()))) {
      if (const CHealthInfoMP1* const health = actor->GetHealthInfo(mgr)) {
        const float maxEnergy = logic.GetTotalBossEnergy();
        float bossEnergy = CMath::CeilingF(health->GetHP());
        if (bossEnergy > 0.f) {
          // The bar never looks empty while the boss lives.
          bossEnergy = CMath::FastMax(maxEnergy * 0.005f + 1.1920929e-7f, bossEnergy);
        }
        mBossEnergyInterface->SetEnemyEnergyBarParms(
            true, bossEnergy, maxEnergy, CStringTableMPT::GetString(logic.GetEnergyBarActorStringId()),
            logic.GetXb50());
      } else {
        mBossEnergyInterface->SetEnemyEnergyBarParms(false, 0.f, 0.f, rstl::u16string_l(u""), true);
      }
    } else {
      mBossEnergyInterface->SetEnemyEnergyBarParms(false, 0.f, 0.f, rstl::u16string_l(u""), true);
    }
  }
}

void CSamusHudMP1::UpdateMissile(float dt, const CStateManager& mgr, bool init) {
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  const CPlayerGunMP1& gun = *GameLogicMP1(mgr).GetPlayer()->GetPlayerGun();
  const int mode = gun.GetMissileMode();
  const int amount = state.GetItemAmount(CPlayerStateMP1::kIT_Missiles);
  const int capacity = state.GetItemCapacity(CPlayerStateMP1::kIT_Missiles);
  const float charge = gun.GetChargePercentage();
  if (mMissileInterface.get() != nullptr) {
    mMissileInterface->SetChargeBeamFactor(charge);
  }
  if (!init && amount == mMissileAmount && mode == mMissileMode && capacity == mMissileCapacity) {
    return;
  }
  if (mMissileInterface.get() != nullptr) {
    if (mMissileCapacity != capacity) {
      mMissileInterface->SetMissileCapacity(capacity);
    }
    if (mMissileAmount != amount) {
      mMissileInterface->SetNumMissiles(amount, mgr);
    }
    if (mMissileMode != mode) {
      mMissileInterface->SetIsMissilesActive(mode == CPlayerGunMP1::kMM_Active);
    }
  }
  mMissileAmount = amount;
  mMissileMode = mode;
  mMissileCapacity = capacity;
}

void CSamusHudMP1::UpdateBallMode(const CStateManager& mgr, bool init) {
  if (mBallInterface.get() == nullptr) {
    return;
  }
  const CPlayerStateMP1& state = *GameLogicMP1(mgr).GetPlayerState();
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CPlayerGunMP1& gun = *player.GetPlayerGun();
  const int powerBombs = state.GetItemAmount(CPlayerStateMP1::kIT_PowerBombs);
  const int powerBombCapacity = state.GetItemCapacity(CPlayerStateMP1::kIT_PowerBombs);
  const int bombs = gun.IsBombReady() ? gun.GetBombsPending() : 0;
  const bool hasBombs = state.HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs);
  mBallInterface->Set(powerBombs, powerBombCapacity, bombs, hasBombs,
                      gun.IsPowerBombReady() && player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed,
                      false); // whatever init says
}

void CSamusHudMP1::ApplyHudOptions() {
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->ApplyHudOptions();
  }
  if (mHelmetInterface.get() != nullptr) {
    mHelmetInterface->ApplyHudOptions();
  }
  if (mBallInterface.get() != nullptr) {
    mBallInterface->ApplyHudOptions();
  }
}

void CSamusHudMP1::SetupHUDTransformDataForTransition(const CStateManager& mgr) {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  if (mLoadedBaseHudFrame == nullptr) {
    return;
  }
  if (const CGuiCamera* const camera = mLoadedBaseHudFrame->GetFrameCamera()) {
    state.SetHUDTransformData(camera->GetProjectionState(), camera->GetViewToWorldTransform());
  }
}

void CSamusHudMP1::InitializeDamageLight() {}

void CSamusHudMP1::UninitializeFrameGlueMutable() {
  mBossEnergyInterface.reset();
  mEnergyInterface.reset();
  mDecoInterface.reset();
  mThreatInterface.reset();
  mMissileInterface.reset();
  mFreeLookInterface.reset();
  mBallInterface.reset();
  mDamageLight = nullptr;
  if (mSetState == kHS_Ball) {
    mRadarInterface->SetIsVisibleGame(false);
    mVisorMenu->SetIsVisibleGame(false);
    mBeamMenu->SetIsVisibleGame(false);
  }
}

void CSamusHudMP1::ClearHudMemo() {
  if (sSamusHud != nullptr) {
    sSamusHud->InternalClearHudMemo();
  }
}

void CSamusHudMP1::InternalClearHudMemo() {
  if (!mMessageShown) {
    return;
  }
  const CHUDMemoParmsMP1 parms(1.1920929e-7f, true, true, true, true, 1);
  mMemoParms = parms;
  mMemoStrings.reset();
  SetMessage(rstl::u16string_l(u""), "", parms);
}

void CSamusHudMP1::DisplayHudMemo(uint stringId, int part, const CHUDMemoParmsMP1& parms) {
  if (sSamusHud != nullptr) {
    sSamusHud->InternalDisplayHudMemo(stringId, part, parms);
  }
}

void CSamusHudMP1::InternalDisplayHudMemo(uint stringId, int part, const CHUDMemoParmsMP1& parms) {
  mMemoParms = parms;
  mMemoStrings.reset(NEW CStringTableMPT(stringId));
  mMemoIndex = part;
}

void CSamusHudMP1::DisplayHudMemo(const rstl::u16string& text, const char* name, const CHUDMemoParmsMP1& parms) {
  if (sSamusHud != nullptr) {
    sSamusHud->InternalDisplayHudMemo(text, name, parms);
  }
}

void CSamusHudMP1::InternalDisplayHudMemo(const rstl::u16string& text, const char* name,
                                          const CHUDMemoParmsMP1& parms) {
  SetMessage(text, name, parms);
}

void CSamusHudMP1::UpdatePulse(const CStateManager& mgr, float dt) {
  const bool cinematic = TCastToConstPtr< CCinematicCameraMP1 >(
                             GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr)) != nullptr;
  const float previous = mEnergyLowTimer;
  mEnergyLowTimer = fmodf(previous + dt, 0.5f);
  mEnergyLowPulse = (mEnergyLowTimer < 0.25f ? mEnergyLowTimer : 0.5f - mEnergyLowTimer) * 4.f;
  if (!cinematic && mEnergyLow && mEnergyLowTimer < previous) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_warning_02_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                          0);
  }
}

void CSamusHudMP1::UpdateHudDynamicLights(float dt, const CStateManager& mgr) {}

void CSamusHudMP1::UpdateVideoBands(float dt, const CStateManager& mgr) {
  for (int i = 0; i < 4; ++i) {
    if (CGuiModel* const model = mVideoBands[i].mModel) {
      model->SetIsVisible(false);
    }
  }
}

void CSamusHudMP1::UpdateStaticInterference(float dt, const CStateManager& mgr) {
  const float target = GameLogicMP1(mgr).GetPlayerState()->GetStaticInterference().GetTotalInterference();
  const float previous = mStaticInterference;
  if (target > previous) {
    mStaticInterference = CMath::NeonMin(target, previous + dt);
  } else if (target < previous) {
    mStaticInterference = CMath::NeonMax(target, previous - dt);
  }
  if (mLatestFirstPerson) {
    UpdateStaticInterferenceSound(dt, mStaticSoundHigh, previous, mStaticCycleTimerHigh, 0.1f,
                                  NMP1AudioSounds::SFXui_x_static_lp_00_looped);
    UpdateStaticInterferenceSound(dt, mStaticSoundLow, previous, mStaticCycleTimerLow, 0.5f,
                                  NMP1AudioSounds::SFXui_x_static_lp_01_looped);
  }
  if (mStaticInterference > 0.f) {
    mStaticFilter.SetFilter(CCameraFilterPass::kFT_Blend, CCameraFilterPass::kFS_RandomStatic, 0.f,
                            CColor4f(1.f, 1.f, 1.f, mStaticInterference), rstl::optional_object< CToken >(),
                            rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
  } else {
    mStaticFilter.DisableFilter(0.f);
  }
}

void CSamusHudMP1::UpdateStaticInterferenceSound(float dt, CAudioHandle& handle, float interference, float& cycleTimer,
                                                 float threshold, CObjectId sound) {
  if ((interference > threshold && mStaticInterference <= threshold) ||
      (interference <= threshold && mStaticInterference > threshold)) {
    cycleTimer = 0.f;
  } else if (cycleTimer < 0.1f) {
    cycleTimer = CMath::NeonMin(0.1f, cycleTimer + dt);
    if (cycleTimer == 0.1f) {
      if (mStaticInterference > threshold) {
        if (handle == CAudioHandle::NullHandle()) {
          handle = NMP1AudioUtils::CSfxManager::SfxStart(sound, 0x7f, 0x40, true, 0x7f, true, 0);
        }
      } else {
        handle.Stop();
        handle.SetNull();
      }
    }
  }
}

CSamusHudMP1::EHudState CSamusHudMP1::GetDesiredHudState(const CStateManager& mgr) const {
  switch (GameLogicMP1(mgr).GetPlayer()->GetMorphballTransitionState()) {
  case CPlayerMP1::kMS_Morphed:
  case CPlayerMP1::kMS_Morphing:
  case CPlayerMP1::kMS_Unmorphing:
    return kHS_Ball;
  default:
    break;
  }
  switch (GameLogicMP1(mgr).GetPlayerState()->GetTransitioningVisor()) {
  case CPlayerStateMP1::kPV_Combat:
    return kHS_Combat;
  case CPlayerStateMP1::kPV_XRay:
    return kHS_XRay;
  case CPlayerStateMP1::kPV_Scan:
    return kHS_Scan;
  case CPlayerStateMP1::kPV_Thermal:
    return kHS_Thermal;
  default:
    return kHS_None;
  }
}

void CSamusHudMP1::OnEnterFirstPersonMode(const CStateManager& mgr) {
  UpdateStaticInterferenceSound(0.f, mStaticSoundHigh, 0.f, mStaticCycleTimerHigh, 0.1f,
                                NMP1AudioSounds::SFXui_x_static_lp_00_looped);
  UpdateStaticInterferenceSound(0.f, mStaticSoundLow, 0.f, mStaticCycleTimerLow, 0.5f,
                                NMP1AudioSounds::SFXui_x_static_lp_01_looped);
}

void CSamusHudMP1::OnExitFirstPersonMode(const CStateManager& mgr) {
  mStaticSoundHigh.Stop();
  mStaticSoundHigh.SetNull();
  mStaticSoundLow.Stop();
  mStaticSoundLow.SetNull();
}

void CSamusHudMP1::PausedUpdate(const CStateManager& mgr, float dt, float target, float speed) {
  const float step = dt * speed;
  if (mHelmetFactor < target) {
    mHelmetFactor = CMath::FastMin(CMath::FastMax(mHelmetFactor, mHelmetFactor + step), target);
  } else {
    mHelmetFactor = CMath::FastMin(CMath::FastMax(target, mHelmetFactor - step), mHelmetFactor);
  }
}

void CSamusHudMP1::DrawTargetingReticle(const CStateManager& mgr) const {
  switch (mNextState) {
  case kHS_Combat:
  case kHS_XRay:
  case kHS_Thermal:
  case kHS_Scan:
    mTargetingManager.Draw(mgr, false);
    break;
  default:
    break;
  }
}

void CSamusHudMP1::ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input) {
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->ProcessControllerInput(mgr);
  }
}

const CTargetingManagerMP1& CSamusHudMP1::GetTargetingManager() const { return mTargetingManager; }

void CSamusHudMP1::SetScanWindowColor(const CColor4f& color) {
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->SetScanWindowColor(color);
  }
}

void CSamusHudMP1::ReparseHudMemo() { sSamusHud->mMessagePane->TextSupport().ClearBuffer(); }

void CSamusHudMP1::SetColorAssistModeForTextPanes(EColorAssistMode mode) {
  if (mLoadedBaseHudFrame != nullptr) {
    mLoadedBaseHudFrame->SetColorAssistModeForTextPanes(mode);
  }
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->SetColorAssistModeForTextPanes(mode);
  }
}

void CSamusHudMP1::InitializeFrameGluePermanent(const CStateManager& mgr) {
  mBasePivot = mLoadedBaseHudFrame->FindWidget("basewidget_pivot");
  mHelmetPivot = mLoadedHelmetFrame->FindWidget("BaseWidget_Pivot");
  mAutoMapperModel = static_cast< CGuiModel* >(mLoadedBaseHudFrame->FindWidget("model_automapper"));
  mCounterPane = static_cast< CGuiTextPane* >(mLoadedBaseHudFrame->FindWidget("textpane_counter"));
  mCounterPane->TextSupport().SetFontColor(gpTweakGuiColors->GetHudCounterFill());
  mCounterPane->TextSupport().SetOutlineColor(gpTweakGuiColors->GetHudCounterOutline());
  mCounterGlowModel = static_cast< CGuiModel* >(mLoadedBaseHudFrame->FindWidget("model_counterGlow"));
  mMessageWidget = mLoadedBaseHudFrame->FindWidget("basewidget_message");
  for (CGuiWidget* child = mMessageWidget->ChildWidget(); child != nullptr; child = child->NextWidget()) {
    child->SetIsAlwaysDepthRead(false);
  }
  mMessagePane = static_cast< CGuiTextPane* >(mLoadedBaseHudFrame->FindWidget("textpane_message"));
  mButtonPane = static_cast< CGuiTextPane* >(mLoadedBaseHudFrame->FindWidget("textpane_button"));
  mButtonPane->TextSupport().SetText(CStringTableMPT::GetString("MapScreen"), nullptr, false, CGuiTextSupport::kFR_No);
  mNoButtonFrameModel = static_cast< CGuiModel* >(mLoadedBaseHudFrame->FindWidget("model_frameNoButton"));
  CRandom16 random(rand());
  for (int i = 0; i < 4; ++i) {
    SVideoBand& band = mVideoBands[i];
    band.mModel = static_cast< CGuiModel* >(
        mLoadedBaseHudFrame->FindWidget(rstl::string(CBasics::Stringize("%s%d", "model_videoband", i))));
    band.mRandA = random.RangeF(0.f, 1.f) * 60.f + 6.f;
    band.mRandB = random.RangeF(0.f, 1.f) * 240.f + 16.f;
  }
  x738_ = 0;
  mMessagePane->SetIsAlwaysDepthRead(false);
  mMessageWidget->SetVisibility(false, NGuiUtils::kTM_Children);
  mMessagePane->TextSupport().SetFontColor(gpTweakGuiColors->GetHudMessageFill());
  mMessagePane->TextSupport().SetOutlineColor(gpTweakGuiColors->GetHudMessageOutline());
  mAutoMapperModel->SetIsAlwaysDepthWrite(true);
  mBaseWidgetIdlePosition = mBasePivot->GetIdleXform().GetTranslation();
  mCameraPosition = mLoadedBaseHudFrame->GetFrameCamera()->GetLocalPosition();
  ApplyHudOptions();
}

void CSamusHudMP1::UpdateThreatAssessment(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CMaterialFilterMP1 filter = CMaterialFilterMP1::MakeInclude(CMaterialListMP1(kMT_Trigger));
  const CPlayerMP1& player = *logic.GetPlayer();
  const CVector3f position = player.GetTransform().GetTranslation();
  CAABox playerBounds(CVector3f(0.f, 0.f, 0.f), CVector3f(0.f, 0.f, 0.f));
  const rstl::optional_object< CAABox > playerTouch = player.GetTouchBounds();
  if (playerTouch.valid()) {
    playerBounds = *playerTouch;
  }
  CAABox bounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  const float range = gpTweakGui->GetThreatRange();
  bounds.AccumulateBounds(CVector3f(position.GetX() - range, position.GetY() - range, position.GetZ() + range));
  bounds.AccumulateBounds(CVector3f(position.GetX() + range, position.GetY() + range, position.GetZ() - range));
  TEntityList nearList;
  logic.BuildNearList(nearList, bounds, filter, nullptr);
  float threatDistance = 9999.f;
  for (TEntityList::const_iterator it = nearList.begin(); it != nearList.end(); ++it) {
    const CScriptTriggerMP1* const trigger = TCastToConstPtr< CScriptTriggerMP1 >(logic.GetObjectById(*it));
    if (trigger != nullptr && (trigger->GetTriggerFlags() & CScriptTriggerMP1::kTFL_DetectPlayer) != 0 &&
        trigger->GetDamageInfo().GetDamage() != 0.f) {
      const rstl::optional_object< CAABox > touchBounds = trigger->GetTouchBounds();
      if (touchBounds.valid()) {
        const CAABox triggerBounds = *touchBounds;
        threatDistance = rstl::min_val(threatDistance, CAABox::DistanceBetween(playerBounds, triggerBounds));
      }
    }
  }
  const float phazon = logic.GetPlayer()->GetPhazonLevel();
  if (phazon > 0.f) {
    threatDistance = rstl::min_val(threatDistance, (1.f - phazon) * gpTweakGui->GetThreatRange());
  }
  if (mThreatInterface.get() != nullptr) {
    mThreatInterface->SetThreatDistance(logic.IsFullThreat() ? 0.f : threatDistance);
  }
}

bool CSamusHudMP1::CheckLoadComplete(const CStateManager& mgr) {
  switch (mLoadPhase) {
  case kLP_Zero:
    if (!mTargetingManager.CheckLoadComplete()) {
      return false;
    }
    mLoadPhase = kLP_One;
  case kLP_One:
    UpdateStateTransition(1.f, mgr);
    if (mNextState != mSetState) {
      return false;
    }
    mLoadPhase = kLP_Two;
  case kLP_Two:
    if (!mCombatVisorModel.TryToCache() || !mScanVisorModel.TryToCache() || !mXRayVisorModel.TryToCache() ||
        !mThermalVisorModel.TryToCache()) {
      return false;
    }
    mLoadPhase = kLP_Three;
  case kLP_Three:
    return true;
  default:
    return false;
  }
}

void CSamusHudMP1::UpdateVisorAndBeamMenus(float dt, const CStateManager& mgr) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CPlayerGunMP1& gun = *player.GetPlayerGun();
  const int currentBeam = gun.GetPrimaryWeaponId();
  const int nextBeam = gun.GetPrimaryDestWeaponId();
  const float beamInterp = CMath::Clamp(0.f, gun.GetHoloTransitionFactor(), 1.f);
  const int visor = GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor();
  const int nextVisor = GameLogicMP1(mgr).GetPlayerState()->GetTransitioningVisor();
  const float visorInterp = GameLogicMP1(mgr).GetPlayerState()->GetVisorTransitionFactor();
  const CGameOptionsMP1::EControlScheme scheme = gpGameState->GetGameOptions().GetCurrentControllerScheme();
  // With two sticks, one set of buttons chooses either of the two.
  if (mBeamMenu.get() != nullptr) {
    mBeamMenu->SetSelection(currentBeam, nextBeam, beamInterp);
    mBeamMenu->SetPlayerHas(BuildPlayerHasBeams(mgr));
    mBeamMenu->SetShowsDecor(scheme == CGameOptionsMP1::kCS_DualStick && player.GetX115c());
  }
  if (mVisorMenu.get() != nullptr) {
    mVisorMenu->SetSelection(visor, nextVisor, visorInterp);
    mVisorMenu->SetPlayerHas(BuildPlayerHasVisors(mgr));
    mVisorMenu->SetShowsDecor(scheme == CGameOptionsMP1::kCS_DualStick && !player.GetX115c());
  }
}

void CSamusHudMP1::UpdateFreeLook(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CFirstPersonCameraMP1* const camera =
      TCastToConstPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr));
  const bool inFreeLook = logic.GetPlayer()->IsInFreeLook() && camera != nullptr;
  const bool lookHeld = logic.GetPlayer()->GetFreeLookStickState();
  const CGameOptionsMP1::EControlScheme scheme = gpGameState->GetGameOptions().GetCurrentControllerScheme();
  bool controlHeld = false;
  if ((scheme == CGameOptionsMP1::kCS_Hybrid || scheme == CGameOptionsMP1::kCS_Classic) && inFreeLook) {
    controlHeld = mgr.GetCommandFrame().GetDigitalHeldInput(
        NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_FreeLook), mgr.GetFinalInput(),
        CCommandFrame::kFM_Filtered);
  }
  if (mLookControlHeld != controlHeld) {
    if (controlHeld) {
      NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_freeon_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                            0);
    } else {
      NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_freeoff_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                            0);
    }
    mLookControlHeld = controlHeld;
  }
  mInFreeLook = inFreeLook;
  const float threshold = 1.f + dt * (0.99999f - 1.f) * 60.f;
  const float previousDot = mLookDeltaDot;
  const CVector3f direction = camera != nullptr ? camera->GetTransform().GetColumn(2) : mFreeLookDirection;
  mLookDeltaDot =
      inFreeLook && lookHeld ? CMath::Clamp(-1.f, CVector3f::Dot(direction, mFreeLookDirection), 1.f) : 1.f;
  mFreeLookDirection = direction;
  if ((previousDot >= threshold && mLookDeltaDot < threshold) ||
      (previousDot < threshold && mLookDeltaDot >= threshold)) {
    mFreeLookCycleTimer = 0.f;
  } else if (mFreeLookCycleTimer < 0.05f) {
    mFreeLookCycleTimer = rstl::min_val(mFreeLookCycleTimer + dt, 0.05f);
    if (mFreeLookCycleTimer == 0.05f) {
      if (scheme == CGameOptionsMP1::kCS_Classic && mLookDeltaDot < threshold) {
        if (mFreeLookSound == CAudioHandle::NullHandle()) {
          mFreeLookSound = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_samrot_lp_00_looped, 0x7f,
                                                                 0x40, true, 0x7f, true, 0);
        }
      } else {
        mFreeLookSound.Stop();
        mFreeLookSound.SetNull();
      }
    }
  }
  if (camera != nullptr) {
    const CMatrix3f rotation = camera->GetTransform().BuildMatrix3f();
    const CUnitVector3f cameraDirection(rotation.GetColumn(2));
    const CUnitVector3f horizon(CVector3f(cameraDirection.GetX(), 0.f, cameraDirection.GetZ()));
    float angle = __builtin_fabsf(acosf(CMath::Clamp(-1.f, CVector3f::Dot(cameraDirection, horizon), 1.f)));
    if (!(cameraDirection.GetY() >= 0.f)) {
      angle = -angle;
    }
    if (mFreeLookInterface.get() != nullptr) {
      mFreeLookInterface->SetFreeLookState(inFreeLook, lookHeld,
                                           logic.GetPlayer()->GetOrbitTargetId() != kInvalidUniqueId, angle);
    }
    if (!(mFreeLookSound == CAudioHandle::NullHandle())) {
      float pitch = angle * gpTweakGui->GetFreeLookSfxPitchScale() / (CMath::skPi / 2.f);
      if (!gpTweakGui->GetNoAbsoluteFreeLookSfxPitch()) {
        pitch = __builtin_fabsf(pitch);
      }
      // Like the GameCube's, which had its middle at 0x2000.
      mFreeLookSound.SetPitchBend((static_cast< int >(pitch + 8192.f) - 0x2000) * (1.f / 8192.f));
    }
  }
}

CColor4f CSamusHudMP1::BuildHelmetLightColor(const CColor4f& color, const CStateManager& mgr) const {
  const int visor = GameLogicMP1(mgr).GetPlayerState()->GetCurrentVisor();
  const float factor = GameLogicMP1(mgr).GetPlayerState()->GetVisorTransitionFactor();
  CColor4f result = color;
  switch (visor) {
  case CPlayerStateMP1::kPV_XRay: {
    const float gray = result.GetRed() * 0.3f + result.GetGreen() * 0.6f + result.GetBlue() * 0.1f;
    result = CColor4f(gray, gray, gray, 1.f);
    break;
  }
  case CPlayerStateMP1::kPV_Scan:
    result = CColor4f::Modulate(
        result, CColor4f::Lerp(skWhite, gpTweakGuiColors->GetScanVisorHudLightMultiply(), factor));
    break;
  case CPlayerStateMP1::kPV_Thermal:
    result = CColor4f::Modulate(result, gpTweakGuiColors->GetThermalVisorHudLightMultiply());
    break;
  default:
    break;
  }
  return result;
}

// How much of a part of the display is left when the cursor is that near to it.
static inline float CalculateCursorAlpha(const CVector2f& cursor, float x, float y, float start, float range) {
  return CMath::Clamp(0.2f, (CVector2f(cursor.GetX() - x, cursor.GetY() - y).Magnitude() - start) / range, 1.f);
}

void CSamusHudMP1::UpdateRadarAndMapAlpha(float dt, const CStateManager& mgr) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  const CVector2f& cursor = player.GetAimingCursor().GetCursor2D();
  if (player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
    mRadarCursorAlpha = 1.f;
    mMapCursorAlpha = 1.f;
    mVisorMenuCursorAlpha = 1.f;
    mBeamMenuCursorAlpha = 1.f;
    x6c4_ = 1.f;
    x6c8_ = 1.f;
    mEnergyCursorAlpha = 1.f;
    return;
  }
  mRadarCursorAlpha = CalculateCursorAlpha(cursor, -0.835f, 0.4f, 0.05f, 0.15f);
  mMapCursorAlpha = CalculateCursorAlpha(cursor, 0.835f, 0.4f, 0.05f, 0.15f);
  mVisorMenuCursorAlpha = CalculateCursorAlpha(cursor, -0.835f, -0.44f, 0.05f, 0.15f);
  mBeamMenuCursorAlpha = CalculateCursorAlpha(cursor, 0.835f, -0.44f, 0.05f, 0.15f);
  x6c4_ = CalculateCursorAlpha(cursor, 0.92f, 0.f, 0.1f, 0.3f);
  x6c8_ = CalculateCursorAlpha(cursor, 0.92f, 0.3f, 0.1f, 0.15f);
  const float x = CMath::Clamp(0.f, __builtin_fabsf(cursor.GetX()) - 0.4f, 1.f);
  const float y = CMath::Clamp(0.f, __builtin_fabsf(cursor.GetY() - 0.5f) - 0.1f, 1.f);
  mEnergyCursorAlpha = x < 0.1f && y < 0.1f ? CMath::Clamp(0.2f, rstl::max_val(x, y) / 0.1f, 1.f) : 1.f;
}

void CSamusHudMP1::UpdateHelmetFactor(float dt, const CStateManager& mgr) {
  const CPlayerMP1& player = *GameLogicMP1(mgr).GetPlayer();
  float y = player.GetAimingCursor().GetCursor2D().GetY();
  const float limit = y < 0.f ? 0.45f : 0.4f;
  if (__builtin_fabsf(mLastCursorY) > 0.25f && __builtin_fabsf(y) < __builtin_fabsf(mLastCursorY) && __builtin_fabsf(y) > 0.25f) {
    y = mLastCursorY;
  }
  const float factor = CMath::Clamp(0.f, (__builtin_fabsf(y) - limit) / (1.f - limit), 1.f);
  const float target = player.GetAimingCursor().IsHiddenForCSI() ? 0.f : factor;
  const float step = dt * 0.5f;
  float next = CMath::FastFSel(mHelmetFactor - target, CMath::FastMin(CMath::FastMax(target, mHelmetFactor - step), mHelmetFactor),
                               CMath::FastMin(CMath::FastMax(mHelmetFactor, mHelmetFactor + step), target));
  if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphing) {
    next = 1.f - player.GetMorphFactor();
  } else if (player.GetMorphballTransitionState() == CPlayerMP1::kMS_Morphing) {
    next = rstl::max_val(next, player.GetMorphFactor());
  }
  mHelmetFactor = next;
  mLastCursorY = y;
}

void CSamusHudMP1::Touch(const CStateManager& mgr) {
  const CObjectId id = CObjectId::Invalid();
  const rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->GetMasterScene();
  const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images = NControlMapper::GetCommandImageVector(mgr.GetFinalInput());
  if (mLoadedHelmetFrame != nullptr) {
    mLoadedHelmetFrame->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
  if (mLoadedBaseHudFrame != nullptr) {
    mLoadedBaseHudFrame->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
  if (mLoadedSelectedHud != nullptr) {
    mLoadedSelectedHud->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
  if (mRadarInterface.get() != nullptr) {
    mRadarInterface->Touch(*gpResourceStore, *gpResourceFactory, id, scene);
  }
  mTargetingManager.Touch(*gpResourceStore, *gpResourceFactory, id, scene);
}

void CSamusHudMP1::UpdateStateTransition(float dt, const CStateManager& mgr) {
  if (mPreLoadCountdown == 0) {
    const EHudState desired = GetDesiredHudState(mgr);
    if (desired != mSetState) {
      mSetState = desired;
      mTransitionT = desired == kHS_Ball || mNextState == kHS_Ball ? 1.1920929e-7f : mTransitionT;
      mTransitionState = kTS_Countdown;
    }
  }
  switch (mTransitionState) {
  case kTS_Countdown:
    if (mPreLoadCountdown == 0) {
      mTransitionT = __builtin_fmaxf(mTransitionT - 5.f * dt, 0.f);
      if (mTransitionT == 0.f) {
        mPreLoadCountdown = 2;
        if (mLoadedSelectedHud != nullptr) {
          mLoadedSelectedHud->ReleaseSceneNodeProxies();
          mLoadedSelectedHud = nullptr;
        }
      }
    } else {
      --mPreLoadCountdown;
      if (mPreLoadCountdown == 0) {
        UninitializeFrameGlueMutable();
        mSelectedHud.clear();
        switch (mSetState) {
        case kHS_Combat:
          mSelectedHud = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_CombatHud"));
          mSelectedHud->Lock();
          break;
        case kHS_XRay:
          mSelectedHud = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_XRayHudNew"));
          mSelectedHud->Lock();
          break;
        case kHS_Thermal:
          mSelectedHud = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_ThermalHud"));
          mSelectedHud->Lock();
          break;
        case kHS_Scan:
          mSelectedHud = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_ScanHud"));
          mSelectedHud->Lock();
          break;
        case kHS_Ball:
          mSelectedHud = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_BallHud"));
          mSelectedHud->Lock();
          break;
        default:
          mSelectedHud.clear();
          break;
        }
        mTransitionState = kTS_Loading;
      }
    }
    if (mTransitionState != kTS_Loading) {
      return;
    }
  case kTS_Loading:
    if (mSelectedHud.valid()) {
      if (mSelectedHud->TryToCache()) {
        mLoadedSelectedHud = mSelectedHud->GetLast();
        mCurrentState = mNextState;
        mNextState = mSetState;
        InitializeFrameGlueMutable(mgr);
        mTransitionState = kTS_Transitioning;
      }
    } else {
      mCurrentState = mNextState;
      mNextState = mSetState;
      mTransitionState = kTS_NotTransitioning;
    }
    break;
  case kTS_Transitioning:
    mTransitionT = __builtin_fminf(dt * 5.f + mTransitionT, 1.f);
    if (mTransitionT == 1.f) {
      mTransitionState = kTS_NotTransitioning;
    }
    break;
  case kTS_NotTransitioning:
    break;
  }
}

void CSamusHudMP1::SetMessage(const rstl::u16string& text, const char* name, const CHUDMemoParmsMP1& parms) {
  const bool visible = mMessageWidget->GetIsVisible();
  if (visible && !parms.IsHintMemo() && parms.GetPriority() < 1) {
    return;
  }
  if (mMessageTime > 0.f && parms.GetPriority() < mMemoPriority) {
    return;
  }
  if (visible && !parms.IsHintMemo()) {
    gpGameState->RedundantHintManager().DelayHighestPriorityActiveHint(30.f);
  }
  if (parms.IsFadeOutOnly()) {
    mMessageTime = 1.f;
    mMessageDelay = 0.f;
    if ((parms.IsHintMemo() || parms.GetPriority() >= 1) && visible) {
      NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_hintoff_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                            0);
    }
    return;
  }
  mMessagePane->SetColor(skWhite);
  mMessageWidget->SetColor(skWhite);
  mMessageWidget->SetVisibility(false, NGuiUtils::kTM_Children);
  CGuiWidget* const pane = parms.IsHintMemo() ? mMessageWidget : mMessagePane;
  pane->SetVisibility(true, NGuiUtils::kTM_Children);
  CColor4f color = pane->GetColor();
  color.SetAlpha(0.f);
  pane->SetColor(color);
  mNoButtonFrameModel->SetVisibility(!parms.IsHintMemo() && text.size() != 0, NGuiUtils::kTM_Children);
  mMessagePane->TextSupport().SetTypeWriteEffectOptions(true, 0.1f, 40.f);
  if (parms.IsClearMemoWindow()) {
    mLastSfxChars = 0.f;
    mMessagePane->TextSupport().SetCurTime(0.f);
    mMessagePane->TextSupport().SetText(text, name, false, CGuiTextSupport::kFR_No);
  } else if (mMessagePane->TextSupport().GetText().size() == 0) {
    mLastSfxChars = 0.f;
    mMessagePane->TextSupport().AddText(text);
  } else {
    rstl::u16string line = rstl::u16string_l(u"\n");
    line += text;
    mMessagePane->TextSupport().AddText(line);
  }
  mMessageTime = parms.GetDisplayTime();
  mMessageDelay = parms.GetX10();
  mMessageRunsInCinematics = parms.GetXb();
  mMessageShown = parms.GetXc();
  mMemoPriority = parms.GetPriority();
  if (parms.IsHintMemo()) {
    if (!visible) {
      mAButtonPulse = 0.f;
      mMessageTextScale = 0.f;
      NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_hinton_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                            0);
    }
  } else {
    mMessageWidget->SetO2PTransform(mMessageWidget->GetIdleXform());
  }
}

void CSamusHudMP1::UpdateHudDamage(float dt, const CStateManager& mgr, uint helmetVis) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CVisorEffectManagerMP1& visorEffects = *logic.GetVisorEffectManager();
  if (logic.GetPlayer()->WasDamaged() && logic.GetGameState() == CStateManagerGameLogicMP1::kGS_Running) {
    mDamageTime += dt;
  } else {
    mDamageTime = 0.f;
  }
  const float pulseDuration = gpTweakGui->GetHudDamagePulseDuration();
  const float halfDuration = pulseDuration * 0.5f;
  const float pulseTime = __builtin_fabsf(fmodf(mDamageTime, pulseDuration));
  mDamageLightPulser = pulseTime < halfDuration ? pulseTime / halfDuration : (pulseDuration - pulseTime) / halfDuration;
  const float damage = CMath::NeonMin(logic.GetPlayer()->GetDamageAmount(), 0.5f);
  mDamageLightPulser = CMath::Clamp(0.f, gpTweakGui->GetHudDamageColorGain() * (mDamageLightPulser * damage), 1.f);
  if (mDamageFilterAmount > 0.f) {
    mDamageFilterAmount = CMath::NeonMax(mDamageFilterAmount - dt, 0.f);
    if (mDamageFilterAmount == 0.f) {
      mDamageSound.Stop();
      mDamageSound.SetNull();
    }
  } else {
    mTimeSinceDamage += dt;
  }
  const float peak = mDamageFilterAmountStart * gpTweakGui->GetHudDamagePeakFactor();
  CColor4f ambientColor = logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed
                              ? gpTweakGuiColors->GetX3a8()
                              : gpTweakGuiColors->GetDamageAmbientColor();
  const float amount = mDamageFilterAmount > peak
                           ? (mDamageFilterAmountStart - mDamageFilterAmount) / (mDamageFilterAmountStart - peak)
                           : mDamageFilterAmount / peak;
  const float gradientAmount = CMath::FastMin(0.05f, amount);
  const float gain = CMath::Clamp(0.f, amount * mDamageFilterAmountGain, 1.f);
  ambientColor.SetAlpha(ambientColor.GetAlpha() * gain);
  CColor4f pulseColor = gpTweakGuiColors->GetDamageAmbientPulseColor();
  pulseColor.SetAlpha(mDamageLightPulser * pulseColor.GetAlpha());
  CColor4f filterColor = CColor4f::Add(ambientColor, pulseColor);
  if (filterColor.GetAlpha() > 0.f) {
    if (mDamageFilterAmountStart - peak < dt + dt) {
      filterColor.SetAlpha(filterColor.GetAlpha() * 0.25f);
    }
    const float strength = CMath::Clamp(0.f, gain + mDamageLightPulser, 1.f);
    const bool tinted = visorEffects.HasDamageTintOverride();
    if (strength != 1.f && tinted) {
      rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData > gradient;
      const NCameraFilterMP1::SRadialGradientColorData colors = {
          CColor4f::Add(CColor4f::Scale(filterColor, gradientAmount),
                        CColor4f::Scale(visorEffects.GetInnerTintColor(), 1.f - gradientAmount)),
          CColor4f::Add(CColor4f::Scale(filterColor, gradientAmount),
                        CColor4f::Scale(visorEffects.GetOuterTintColor(), 1.f - gradientAmount)),
          visorEffects.GetTintColor()};
      gradient = colors;
      mDamageFilter.SetFilter(CCameraFilterPass::kFT_Add, CCameraFilterPass::kFS_TintedRadialGradient, 0.f,
                              skWhite, rstl::optional_object< CToken >(), gradient);
    } else {
      mDamageFilter.SetFilter(CCameraFilterPass::kFT_Add, CCameraFilterPass::kFS_Fullscreen, 0.f, filterColor,
                              rstl::optional_object< CToken >(),
                              rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
    }
  } else if (visorEffects.HasDamageTintOverride()) {
    const NCameraFilterMP1::SRadialGradientColorData colors = {
        visorEffects.GetInnerTintColor(), visorEffects.GetOuterTintColor(), visorEffects.GetTintColor()};
    mDamageFilter.SetFilter(CCameraFilterPass::kFT_Multiply, CCameraFilterPass::kFS_TintedRadialGradient, 0.f,
                            skWhite, rstl::optional_object< CToken >(),
                            rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >(colors));
  } else {
    mDamageFilter.DisableFilter(0.f);
  }
  if (mDamagePracticals > 0.f) {
    mDamagePracticals = CMath::NeonMax(mDamagePracticals - dt, 0.f);
    const float practicals = mDamagePracticals / mDamagePracticalsStart;
    if (mEnergyInterface.get() != nullptr) {
      mEnergyInterface->SetFlashMagnitude(practicals);
    }
    const float flash = CMath::NeonMin(practicals * mDamagePracticalsGain, 1.f);
    mHelmetInterface->SetFlashMagnitude(flash);
    if (mDecoInterface.get() != nullptr) {
      mDecoInterface->SetDamageFlashMagnitude(flash);
      if (mDamageLight != nullptr) {
        CColor4f color = mDamageLight->GetColor();
        color.SetAlpha(flash);
        mDamageLight->SetColor(color);
      }
    }
  }
  bool shaken = false;
  if (mDecoShakeTranslateAmount > 0.f) {
    mDecoShakeTranslateVelocity += dt * -60.f * gpTweakGui->GetDecoDamageShakeDeceleration();
    mDecoShakeTranslateAmount = CMath::NeonMax(mDecoShakeTranslateAmount + mDecoShakeTranslateVelocity, 0.f);
    shaken = true;
  }
  if (mDecoShakeAmount > 0.f) {
    mDecoShakeAmount = CMath::NeonMax(mDecoShakeAmount - dt, 0.f);
    const float rotate = rstl::min_val(gpTweakGui->GetMaxDecoDamageShakeRotate(),
                                       mDecoShakeAmount / mDecoShakeAmountStart * mDecoShakeAmountGain);
    CRandom16 random(rand());
    const CQuaternion pitch =
        CQuaternion::PitchRotation(CRelAngle::FromRadians(rotate * random.RangeF(0.f, 1.f) * -0.62831855f));
    const CQuaternion yaw =
        CQuaternion::YawRotation(CRelAngle::FromRadians(rotate * random.RangeF(0.f, 1.f) * 0.62831855f));
    mHudLagShakeRotation = CQuaternion::Multiply(pitch, yaw);
    float vectors[3][3] = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}};
    CRandom16 componentRandom(rand());
    for (int i = 0; i < 4; ++i) {
      float shake = rotate * (componentRandom.RangeF(0.f, 1.f) - 0.5f);
      const int component = componentRandom.Next() % 9;
      // Chosen with the GameCube game's axes: its y is -z here, its z is y.
      int axis = component / 3;
      if (axis == 1) {
        axis = 2;
        shake = -shake;
      } else if (axis == 2) {
        axis = 1;
      }
      int vector = component % 3;
      if (vector == 1) {
        vector = 2;
        shake = -shake;
      } else if (vector == 2) {
        vector = 1;
      }
      vectors[vector][axis] += shake;
    }
    mDecoShakeRotate = CMatrix3f(CVector3f(vectors[0][0], vectors[0][1], vectors[0][2]),
                                 CVector3f(vectors[1][0], vectors[1][1], vectors[1][2]),
                                 CVector3f(vectors[2][0], vectors[2][1], vectors[2][2]));
    shaken = true;
  }
  const CQuaternion& cameraShake = logic.GetCameraManager()->GetShakeRotation();
  if (!close_enough(cameraShake.GetVector(), CVector3f::skZeroVector, 0.0001f) || shaken) {
    mDecoShakeTranslate =
        mDamageDirection * rstl::min_val(gpTweakGui->GetMaxDecoDamageShakeTranslate(), mDecoShakeTranslateAmount);
    if (mDecoInterface.get() != nullptr) {
      mDecoInterface->SetDamageTransform(cameraShake.BuildTransform() * mDecoShakeRotate,
                                         gpTweakGui->GetHudDecoShakeTranslateGain() * mDecoShakeTranslate);
    }
  }
}

void CSamusHudMP1::UpdateHudLag(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->SetPlayerRotationYaw(logic.GetPlayer()->GetYaw());
  }
  if (!gpGameState->GetGameOptions().GetIsHudLag()) {
    const CQuaternion& cameraShake = logic.GetCameraManager()->GetShakeRotation();
    if (mHelmetInterface.get() != nullptr) {
      mHelmetInterface->SetOrientation(cameraShake.BuildTransform());
      mHelmetInterface->SetOffset(CVector3f::skZeroVector);
    }
    if (mDecoInterface.get() != nullptr) {
      mDecoInterface->SetLeadOrientation(CMatrix3f::skIdentity);
      mDecoInterface->SetHudOrientation(cameraShake);
      mDecoInterface->SetHudOffset(CVector3f::skZeroVector);
    }
    mBasePivot->SetIdleXform(CTransform4f(CMatrix3f::skIdentity, mBasePivot->GetWorldPosition()));
    mLoadedBaseHudFrame->GetFrameCamera()->SetO2WTransform(
        NHudMP1::BuildFinalCameraTransform(cameraShake, mBaseWidgetIdlePosition, mCameraPosition));
    return;
  }
  CUnitVector3f cameraDirection(mCameraDirection.GetX(), mCameraDirection.GetY(), mCameraDirection.GetZ());
  const CGameCameraMP1& current = logic.GetCameraManager()->GetCurrentCamera(mgr);
  const CGameCameraMP1* camera = TCastToConstPtr< CFirstPersonCameraMP1 >(current);
  if (camera == nullptr) {
    // The camera comes out of or goes into the eye of the player.
    if (const CCinematicCameraMP1* const cinematic = TCastToConstPtr< CCinematicCameraMP1 >(current)) {
      if ((cinematic->GetFlags() & CCinematicCameraMP1::kF_IntoPlayerEye) != 0) {
        camera = cinematic;
      }
    } else if (const CAnimatedCameraMP1* const animated = TCastToConstPtr< CAnimatedCameraMP1 >(current)) {
      if (animated->CheckFlag(NCinematicCameraMP1::kCF_IntoPlayerEye)) {
        camera = animated;
      }
    }
  }
  if (camera != nullptr) {
    const CVector3f direction = camera->GetTransform().BuildMatrix3f().GetColumn(2);
    cameraDirection = CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ());
  }
  ApplyClassicLag(cameraDirection, mHudLag, mgr, dt, false);
  ApplyClassicLag(cameraDirection, mInverseHudLag, mgr, dt, true);
  const CVector3f bob = logic.GetPlayer()->GetCameraBob()->GetHelmetBobTranslation();
  const CVector3f offset =
      CVector3f(0.f, bob.GetY(), -0.f) + gpTweakGui->GetHudLagOffsetScale() * mDecoShakeTranslate;
  const CQuaternion rotation = CQuaternion::Multiply(
      CQuaternion::Multiply(logic.GetCameraManager()->GetShakeRotation(), mHudLagShakeRotation), mHudLag);
  if (mHelmetInterface.get() != nullptr) {
    mHelmetInterface->SetOrientation(rotation.BuildTransform());
    mHelmetInterface->SetOffset(offset);
  }
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->SetLeadOrientation(mInverseHudLag.BuildTransform());
    mDecoInterface->SetHudOrientation(rotation);
    mDecoInterface->SetHudOffset(offset);
  }
  mLoadedBaseHudFrame->GetFrameCamera()->SetO2WTransform(
      NHudMP1::BuildFinalCameraTransform(rotation, mBaseWidgetIdlePosition + offset, mCameraPosition));
  mCameraDirection = cameraDirection;
}

void CSamusHudMP1::ApplyClassicLag(const CUnitVector3f& lookDir, CQuaternion& rotation, const CStateManager& mgr,
                                   float dt, bool invert) {
  const CGameOptionsMP1& options = gpGameState->GetGameOptions();
  const CGameOptionsMP1::EControlScheme scheme = options.GetCurrentControllerScheme();
  const bool twoSticks = scheme == CGameOptionsMP1::kCS_DualStick || scheme == CGameOptionsMP1::kCS_Hybrid;
  const CRelAngle maxAngle = CRelAngle::FromRadians(twoSticks ? 0.073303826f : 0.036651913f);
  const CUnitVector3f forward(0.f, 0.f, -1.f);
  const CQuaternion lookRotation =
      CQuaternion::LookAt(CUnitVector3f(lookDir.GetX(), lookDir.GetY(), lookDir.GetZ()), forward,
                          CRelAngle::FromRadians(6.2831855f));
  CQuaternion target = invert ? CQuaternion::LookAt(CUnitVector3f(lookRotation.Transform(mCameraDirection)),
                                                    CUnitVector3f(0.f, 0.f, -1.f), maxAngle)
                              : CQuaternion::LookAt(CUnitVector3f(0.f, 0.f, -1.f),
                                                    CUnitVector3f(lookRotation.Transform(mCameraDirection)), maxAngle);
  if (!twoSticks) {
    target = CQuaternion::Multiply(target, target);
  }
  const CVector3f targetDirection = target.BuildTransform().GetColumn(2);
  const CVector3f currentDirection = rotation.BuildTransform().GetColumn(2);
  const float speed = gpTweakPlayer->GetFreeLookSpeed() * options.GetCameraSpeed();
  const float angle = acosf(CMath::Clamp(-1.f, CVector3f::Dot(targetDirection, currentDirection), 1.f));
  const float step = angle > 0.f ? speed * dt * 0.5f / angle : 0.f;
  float lagSpeed = 18.f;
  if (twoSticks) {
    // A faster camera would leave the display further behind.
    const bool gyro = scheme == CGameOptionsMP1::kCS_Hybrid || options.GetCameraControl(scheme) != 0;
    const float normalX = gyro ? 4.f : 2.3f;
    const float normalY = gyro ? 1.f : 1.1f;
    const float weight = gyro ? 0.7f : 0.9f;
    const CVector2f& sensitivity = options.GetControlSensitivity(
        options.GetCurrentControllerScheme(),
        gyro ? CGameOptionsMP1::kST_CameraGyro : CGameOptionsMP1::kST_CameraStick);
    float x = close_enough(__builtin_fabsf(sensitivity.GetX()), 0.f) ? 1.f : normalX / __builtin_fabsf(sensitivity.GetX());
    float y = close_enough(__builtin_fabsf(sensitivity.GetY()), 0.f) ? 1.f : normalY / __builtin_fabsf(sensitivity.GetY());
    if (x < 1.f) {
      x = 1.f - weight * (1.f - x);
    }
    if (y < 1.f) {
      y = 1.f - weight * (1.f - y);
    }
    lagSpeed = CMath::Clamp(0.25f, CMath::FastMin(x, y), 1.f) * 18.f;
  }
  if (__builtin_fabsf(target.GetScalar() - 1.f) < 5e-7f && __builtin_fabsf(rotation.GetScalar() - 1.f) < 5e-7f) {
    rotation = CQuaternion(1.f, 0.f, 0.f, 0.f);
  } else {
    rotation = CQuaternion::SlerpLocal(rotation, target, CMath::Clamp(0.f, step * (lagSpeed * dt), 1.f));
  }
}

// By what GetRelativeDirection gives.
static const char* const sDamageWidgets[10] = {"model_dmgfront",       "model_dmgback",   "model_dmgup",
                                              "model_dmgupright",     "model_dmgright",  "model_dmgbottomright",
                                              "model_dmgbottom",      "model_dmgbottomleft", "model_dmgleft",   "model_dmgupleft"};

void CSamusHudMP1::ShowDamage(CVector3f position, float damage, float previousDamage, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const int direction = GetRelativeDirection(position, mgr);
  const CFirstPersonCameraMP1* const camera =
      TCastToConstPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr));
  mDamagePracticalsGain =
      gpTweakGui->GetHudDamagePracticalsGainConstant() + gpTweakGui->GetHudDamagePracticalsGainLinear() * damage;
  mDamagePracticalsStart = rstl::max_val(gpTweakGui->GetHudDamagePracticalsInitConstant() +
                                             gpTweakGui->GetHudDamagePracticalsInitLinear() * damage,
                                         1.1920929e-7f);
  mDamagePracticals = mDamagePracticalsStart;
  if (mDamageLight != nullptr) {
    CColor4f color = mDamageLight->GetColor();
    color.SetAlpha(0.f);
    mDamageLight->SetColor(color);
  }
  mDamageLight = mLoadedSelectedHud != nullptr ? mLoadedSelectedHud->FindWidget(sDamageWidgets[direction]) : nullptr;
  // Not again while the same damage goes on.
  const float interval = mDamageTime > mgr.TimeDilation()->GetTimeStep() ? 3.4028235e+38f : 0.25f;
  if (mTimeSinceDamage > interval && mDamageFilterAmount <= 0.f) {
    const bool ball = logic.GetPlayer()->GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed;
    mTimeSinceDamage = 0.f;
    mDamageFilterAmountGain =
        (ball ? gpTweakGui->GetX1f8() : gpTweakGui->GetHudDamageFilterGainConstant()) +
        (ball ? gpTweakGui->GetX1fc() : gpTweakGui->GetHudDamageFilterGainLinear()) * damage;
    mDamageFilterAmountStart = (ball ? gpTweakGui->GetX200() : gpTweakGui->GetHudDamageFilterInitConstant()) +
                               (ball ? gpTweakGui->GetX204() : gpTweakGui->GetHudDamageFilterInitLinear()) * damage;
    mDamageFilterAmount = mDamageFilterAmountStart;
    if (ball && mDamageFilterAmountGain > gpTweakGui->GetX208()) {
      mDamageFilterAmountGain = gpTweakGui->GetX208();
    }
    if (!mDamageSound.IsValid() && logic.IsPlayerAlive(mgr)) {
      mDamageSound = NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXsam_r_damage_lp_00_looped, 0x7f, 0x40,
                                                           true, 0xff, true, 0);
    }
  }
  if (camera != nullptr) {
    const CVector3f toDamage = camera->GetTransform().GetQuickInverse() * position;
    mDecoShakeTranslateVelocity = gpTweakGui->GetHudDecoShakeTranslateVelConstant() +
                                  gpTweakGui->GetHudDecoShakeTranslateVelLinear() * previousDamage;
    mDecoShakeTranslateAmount = mDecoShakeTranslateVelocity;
    mDamageDirection = -toDamage.AsNormalized();
    mDecoShakeAmountGain =
        gpTweakGui->GetDecoShakeGainConstant() + gpTweakGui->GetDecoShakeGainLinear() * previousDamage;
    mDecoShakeAmountStart =
        gpTweakGui->GetDecoShakeInitConstant() + gpTweakGui->GetDecoShakeInitLinear() * previousDamage;
    mDecoShakeAmount = mDecoShakeAmountStart;
  }
}

int CSamusHudMP1::GetRelativeDirection(const CVector3f& position, const CStateManager& mgr) const {
  const CFirstPersonCameraMP1* const camera =
      TCastToConstPtr< CFirstPersonCameraMP1 >(GameLogicMP1(mgr).GetCameraManager()->GetCurrentCamera(mgr));
  if (camera == nullptr) {
    return 0;
  }
  const CTransform4f& xf = camera->GetTransform();
  const CVector3f rotated = xf.TransposeRotate(position - xf.GetTranslation());
  const CVector3f localPosition(-rotated.GetX(), rotated.GetY(), -rotated.GetZ());
  if (position == localPosition) {
    return 0;
  }
  const float halfFov = camera->GetFov() * 0.5f;
  const float horizontalHalfFov = halfFov * camera->GetAspectRatio();
  const float verticalCos = cosf(CMath::Deg2Rad(halfFov));
  const float horizontalCos = cosf(CMath::Deg2Rad(horizontalHalfFov));
  const CVector2f xz = CVector2f(localPosition.GetX(), localPosition.GetZ()).AsNormalizedOrZero();
  const CVector2f xzForward(0.f, -1.f);
  const CVector2f zy = CVector2f(localPosition.GetZ(), localPosition.GetY()).AsNormalizedOrZero();
  const CVector2f zyForward(-1.f, 0.f);
  if (CVector2f::Dot(zy, zyForward) > verticalCos && CVector2f::Dot(xz, xzForward) > horizontalCos) {
    return 0;
  }
  const CVector2f xzBackward = xzForward * -1.f;
  const CVector2f zyBackward = zyForward * -1.f;
  if (CVector2f::Dot(xz, xzBackward) > horizontalCos && CVector2f::Dot(zy, zyBackward) > verticalCos) {
    return 1;
  }
  const CVector3f direction = localPosition.AsNormalized();
  CVector3f testDirection(0.f, 1.f, -0.f);
  const CQuaternion rotation = CQuaternion::RollRotation(CRelAngle::FromRadians(-0.7853982f));
  float bestDot = -1.f;
  int result = -1;
  for (int i = 0; i < 8; ++i) {
    const float dot = CVector3f::Dot(direction, testDirection);
    if (dot > bestDot) {
      bestDot = dot;
      result = i + 2;
    }
    testDirection = rotation.Transform(testDirection);
  }
  return result;
}

void CSamusHudMP1::DrawAttachedEnemyEffect(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float drainTime = logic.GetPlayer()->GetEnergyDrain().GetEnergyDrainTime();
  if (drainTime > 0.f) {
    const float period = gpTweakGui->GetEnergyDrainModPeriod();
    float alpha;
    if (gpTweakGui->GetEnergyDrainSinusoidalPulse()) {
      alpha = (CMath::FastSinR(drainTime * 6.2831855f / period + period * -0.25f) + 1.f) * 0.5f;
    } else {
      const float halfPeriod = period * 0.5f;
      const float phase = __builtin_fabsf(fmodf(drainTime, period));
      alpha = phase < halfPeriod ? phase / halfPeriod : (period - phase) / halfPeriod;
    }
    CColor4f color = gpTweakGuiColors->GetEnergyDrainFilterColor();
    color.SetAlpha(alpha * color.GetAlpha());
    CCameraFilterPass::DrawFilter(
        mgr, 2, *logic.GetStreamedGeometry(),
        gpTweakGui->GetEnergyDrainFilterAdditive() ? CCameraFilterPass::kFT_Add : CCameraFilterPass::kFT_Blend,
        CCameraFilterPass::kFS_Fullscreen, color, rstl::optional_object< CToken >(), 1.f);
  }
}

void CSamusHudMP1::DrawHelmet(const CStateManager& mgr, float camYOff) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetCurrentArea();
  if (area.get() != nullptr) {
    if (const CSceneProxy* const scene = area->GetSceneProxy().get()) {
      logic.GuiRenderCommandState()->SetGroupId(scene->GetGroupId());
    }
  }
  const bool unmorphed = logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;
  if (mLoadedHelmetFrame != nullptr && unmorphed && mNextState != kHS_Ball) {
    const float alpha = mTransitionState == kTS_Transitioning && mCurrentState == kHS_Ball ? mTransitionT : 1.f;
    const CVector3f offset(0.f, 0.f, mHelmetFactor * -15.f);
    mLoadedHelmetFrame->Draw(*logic.GuiRenderCommandState(), 0.f, 0.0006103497f,
                             CGuiWidgetDrawParms(alpha, offset, false));
  }
}

void CSamusHudMP1::DrawVisorOverlay(const CStateManager& mgr, const CFaceplateDecorationMP1& decoration) const {
  if (decoration.ShouldRenderVisorOverlay() && mLoadedBaseHudFrame != nullptr) {
    mLoadedBaseHudFrame->DrawVisorOverlay(*GameLogicMP1(mgr).GuiRenderCommandState(), decoration.GetOverlayTexture(),
                                          decoration.GetOverlayColor());
  }
}

void CSamusHudMP1::Draw(const CStateManager& mgr, float alpha, uint helmetVis, const TDrawFilters& filters) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGuiRenderCommandState& state = *logic.GuiRenderCommandState();
  if (mNextState == kHS_None) {
    return;
  }
  const bool drawRadar = filters.Has(kHDF_Unknown0);
  const bool noStatic = filters.Has(kHDF_Unknown1);
  const bool faceReflection = filters.Has(kHDF_Unknown2);
  const bool unmorphed = logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed;
  mDamageFilter.Draw(mgr, 2);
  if (unmorphed) {
    DrawAttachedEnemyEffect(mgr);
    mStaticFilter.Draw(mgr, 2);
  }
  if (helmetVis != 0) {
    if (helmetVis < 5) {
      if (!noStatic && alpha > 0.f && alpha < 1.f) {
        CCameraFilterPass::DrawFilter(mgr, 1, *logic.GetStreamedGeometry(), CCameraFilterPass::kFT_NoColor,
                                      CCameraFilterPass::kFS_HUDOnlyStatic, skWhite,
                                      rstl::optional_object< CToken >(), 1.f - alpha);
      }
      if (mMissileInterface.get() != nullptr) {
        if (CGuiTextPane* const digits = mMissileInterface->GetMissileDigits()) {
          digits->SetIsAlwaysDepthRead(alpha < 1.f);
        }
      }
      if (mLoadedSelectedHud != nullptr) {
        const CPlayerMP1& player = *logic.GetPlayer();
        float deathAlpha = 1.f;
        if (player.GetDeathTime() > 0.f && player.GetMorphballTransitionState() != CPlayerMP1::kMS_Unmorphed) {
          deathAlpha = CMath::Clamp(0.f, 1.f - player.GetDeathTime() / 6.f, 1.f);
        }
        mLoadedSelectedHud->Draw(
            state, 0.0006103497f, 0.0048828106f,
            CGuiWidgetDrawParms(deathAlpha * mTransitionT * alpha, CVector3f::skZeroVector, faceReflection));
      }
      if (mLoadedBaseHudFrame != nullptr) {
        mLoadedBaseHudFrame->Draw(state, 0.0006103497f, 0.0048828106f,
                                  CGuiWidgetDrawParms(alpha, CVector3f::skZeroVector, false));
        if (const CGuiCamera* const camera = mLoadedBaseHudFrame->GetFrameCamera()) {
          state.SetHUDTransformData(camera->GetProjectionState(), camera->GetViewToWorldTransform());
        }
      }
    }
    if (mDecoInterface.get() != nullptr && mPreLoadCountdown == 0) {
      mDecoInterface->Draw(mgr, state);
    }
  }
  if (drawRadar && helmetVis - 1 < 4 && static_cast< uint >(mNextState) < kHS_Ball) {
    const CPlayerStateMP1& playerState = *logic.GetPlayerState();
    const float visorFactor =
        playerState.GetCurrentVisor() == CPlayerStateMP1::kPV_Combat ? playerState.GetVisorTransitionFactor() : 0.f;
    mRadarInterface->Draw(mgr, visorFactor * alpha * mRadarCursorAlpha);
  }
}

void CSamusHudMP1::Update(float dt, const CStateManager& mgr, uint helmetVis, bool hudVis, bool targetingManager) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerMP1& player = *logic.GetPlayer();
  const CPlayerMP1::EPlayerScanState scanState = player.GetPlayerScanState();
  if (mEnglishHud != gpGameState->GetGameOptions().GetIsEnglishHud()) {
    mEnglishHud = gpGameState->GetGameOptions().GetIsEnglishHud();
    if (mVisorMenu.get() != nullptr) {
      mVisorMenu->ReinitializeStrings();
    }
    if (mBeamMenu.get() != nullptr) {
      mBeamMenu->ReinitializeStrings();
    }
    if (mThreatInterface.get() != nullptr) {
      mThreatInterface->ReinitializeStrings();
    }
    if (mMissileInterface.get() != nullptr) {
      mMissileInterface->ReinitializeStrings();
    }
    if (mDecoInterface.get() != nullptr) {
      mDecoInterface->ReinitializeStrings();
    }
    if (mEnergyInterface.get() != nullptr) {
      mEnergyInterface->ReinitializeStrings();
    }
  }
  UpdateStateTransition(dt, mgr);
  const bool firstPerson = player.GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed &&
                           !logic.GetCameraManager()->IsInCinematicCamera();
  if (firstPerson != mLatestFirstPerson) {
    if (firstPerson) {
      OnEnterFirstPersonMode(mgr);
    } else {
      OnExitFirstPersonMode(mgr);
    }
    mLatestFirstPerson = firstPerson;
  }
  const CPlayerMP1::EPlayerMorphBallStateMP1 ballState = player.GetMorphballTransitionState();
  float morphFactor = 0.f;
  switch (ballState) {
  case CPlayerMP1::kMS_Morphed:
    morphFactor = 1.f;
    break;
  case CPlayerMP1::kMS_Morphing:
    morphFactor = player.GetMorphFactor();
    break;
  case CPlayerMP1::kMS_Unmorphing:
    morphFactor = 1.f - player.GetMorphFactor();
    break;
  default:
    break;
  }
  mViewportScaleY = 1.f - morphFactor * gpTweakGui->GetBallViewportYReduction();
  if (mBallInterface.get() != nullptr) {
    mBallInterface->SetBallModeFactor(morphFactor);
  }
  bool helmetVisible = false;
  bool glowVisible = false;
  bool decoVisible = false;
  if (ballState != CPlayerMP1::kMS_Morphed) {
    switch (helmetVis) {
    case 5:
      helmetVisible = true;
      break;
    case 4:
      glowVisible = true;
    case 3:
      helmetVisible = true;
    case 2:
      decoVisible = true;
      break;
    default:
      break;
    }
  }
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->SetIsVisibleDebug(decoVisible);
  }
  if (mHelmetInterface.get() != nullptr) {
    mHelmetInterface->SetIsVisibleDebug(helmetVisible, glowVisible);
  }
  mAutoMapperModel->SetIsVisible(false);
  UpdatePulse(mgr, dt);
  if (mRadarInterface.get() != nullptr) {
    mRadarInterface->Update(dt, mgr, mRadarCursorAlpha);
  }
  UpdateHudLag(dt, mgr);
  if (mDecoInterface.get() != nullptr) {
    mDecoInterface->Update(dt, mgr);
  }
  if (targetingManager) {
    mTargetingManager.Update(dt, mgr, mDecoInterface.get());
  }
  UpdateHudDamage(dt, mgr, helmetVis);
  UpdateRadarAndMapAlpha(dt, mgr);
  UpdateStaticInterference(dt, mgr);
  if (helmetVis != 0) {
    if (mNextState != kHS_None) {
      UpdateEnergy(dt, mgr, false);
      UpdateFreeLook(dt, mgr);
      if (mNextState == kHS_Ball) {
        UpdateBallMode(mgr, false);
      } else if (static_cast< uint >(mNextState) < kHS_Ball) {
        UpdateThreatAssessment(dt, mgr);
        UpdateMissile(dt, mgr, false);
        UpdateVideoBands(dt, mgr);
      }
    }
    UpdateVisorAndBeamMenus(dt, mgr);
    if (player.WasDamaged() && logic.GetGameState() == CStateManagerGameLogicMP1::kGS_Running) {
      const CVector3f location = player.GetDamageLocationWR();
      const float damage = player.GetDamageAmount();
      const float jostle = player.GetDamageHudJostleAmount();
      ShowDamage(location, damage, jostle, mgr);
    }
  }
  const float doubleTime = dt + dt;
  const float previousPulse = mAButtonPulse;
  if (mMemoIndex == 0) {
    mAButtonPulse += doubleTime;
    if (mAButtonPulse > 1.f) {
      mAButtonPulse -= 2.f;
    }
  }
  mButtonPane->SetColor(CColor4f(1.f, 1.f, 1.f, __builtin_fabsf(mAButtonPulse)));
  const bool cinematic = logic.GetCameraManager()->IsInCinematicCamera();
  if (previousPulse < 0.f && !cinematic && mAButtonPulse >= 0.f && mMessageWidget->GetIsVisible() &&
      (mMessageTime == 0.f || mMessageTime >= 1.f)) {
    NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_hintflas_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                          0);
  }
  const float desiredAlpha = mDecoInterface.get() != nullptr ? mDecoInterface->GetDesiredHudMessageAlpha() : 1.f;
  float messageAlpha = 1.f;
  if (mMessageTime > 0.f) {
    messageAlpha = rstl::min_val(mMessageTime, mMessageDelay > 0.f ? 0.f : 1.f);
  } else if (!mMessagePane->GetIsVisible() && !mMessageWidget->GetIsVisible()) {
    messageAlpha = 0.f;
  }
  bool bossVisible = false;
  if (mBossEnergyInterface.get() != nullptr) {
    mBossEnergyInterface->SetAlpha(1.f - messageAlpha);
    bossVisible = mBossEnergyInterface->GetFader() > 0.f;
  }
  const float textAlpha = CMath::NeonMax(desiredAlpha, 0.f);
  if (mEnergyInterface.get() != nullptr) {
    mEnergyInterface->SetWarningBaseAlpha(rstl::min_val(1.f - messageAlpha, textAlpha));
    mEnergyInterface->SetWarningOffsetEnabled(bossVisible);
  }
  if (mMemoStrings.get() != nullptr &&
      (!logic.GetCameraManager()->IsInCinematicCamera() || mMemoParms.GetXb())) {
    if (mMessageShown || close_enough(mMessageTime, 0.f)) {
      SetMessage(mMemoStrings->GetString(mMemoIndex), "", mMemoParms);
      mMemoStrings.reset();
    }
  }
  if (mMessageTime > 0.f && (!logic.GetCameraManager()->IsInCinematicCamera() || mMessageRunsInCinematics)) {
    if (mMessageDelay > 0.f) {
      mMessageDelay = rstl::max_val(mMessageDelay - dt, 0.f);
    } else {
      mMessageTime = rstl::max_val(mMessageTime - dt, 0.f);
      if (mMessageTime == 0.f) {
        mMessagePane->TextSupport().SetTypeWriteEffectOptions(false, 0.f, 1.f);
        mMessageWidget->SetVisibility(false, NGuiUtils::kTM_Children);
        mMemoPriority = -1;
      }
    }
  }
  const float shownAlpha = scanState == CPlayerMP1::kSS_Scanning ? 0.f : rstl::min_val(textAlpha, messageAlpha);
  CGuiWidget* const messageWidget = mMessageWidget->GetIsVisible() ? mMessageWidget : mMessagePane;
  messageWidget->SetColor(CColor4f(1.f, 1.f, 1.f, shownAlpha));
  float textScale = 1.f;
  if (messageWidget == mMessageWidget) {
    if (mMessageTime > 0.f) {
      mMessageTextScale = rstl::min_val(mMessageTime, mMessageDelay > 0.f ? 0.f : 1.f);
    } else {
      mMessageTextScale = rstl::min_val(mMessageTextScale + dt, 1.f);
    }
    const float t = rstl::max_val((mMessageTextScale - 0.75f) * 4.f, 0.f);
    if (t != 1.f) {
      if (t < 0.7f) {
        textScale = t / 0.7f;
      } else if (t < 0.85f) {
        textScale = ((t - 0.7f) / -0.15f + 1.f) * (1.f - 0.9f) + 0.9f;
      } else {
        textScale = (t - 0.7f - 0.15f) / 0.3f * (1.f - 0.9f) + 0.9f;
      }
    }
    mMessageWidget->SetO2PTransform(mMessageWidget->GetIdleXform() * CTransform4f::Scale(CVector3f(textScale, 1.f, 1.f)));
  }
  const float printed = mMessagePane->TextSupport().GetNumCharactersPrinted();
  const float nextSfxChars = gpTweakGui->GetWorldTransManagerCharsPerSfx() + mLastSfxChars;
  if (printed >= nextSfxChars) {
    mLastSfxChars = nextSfxChars;
    if (!logic.GetCameraManager()->IsInCinematicCamera()) {
      const bool paneVisible = mMessagePane->GetIsVisible() && mMessagePane->GetColor().GetAlpha() > 0.f;
      const bool widgetVisible = mMessageWidget->GetIsVisible();
      if (paneVisible || (widgetVisible && textScale == 1.f)) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_type_00_oneshot, 0x7f, 0x40, true, 0x7f, false,
                                              0);
      }
    }
  }
  const float escapeTime = logic.GetEscapeSequenceTimer();
  if (escapeTime > 0.f) {
    char text[16];
    const int seconds = static_cast< int >(escapeTime);
    sprintf(text, "%02d:%02d:%02d", seconds / 60, seconds % 60, static_cast< int >(escapeTime * 100.f) % 100);
    mCounterPane->TextSupport().SetText(CStringExtras::ConvertToU16String(text), nullptr, false,
                                        CGuiTextSupport::kFR_No);
    mCounterPane->SetIsVisible(true);
    const float counterAlpha = mCounterPane->GetColor().GetAlpha();
    if (!close_enough(counterAlpha, textAlpha)) {
      mCounterAlpha = CMath::Clamp(0.f, (counterAlpha < textAlpha ? dt : dt * -2.f) + mCounterAlpha, 1.f);
    }
    mCounterPane->SetColor(CColor4f(1.f, 1.f, 1.f, mCounterAlpha));
    const bool lastMinute = escapeTime < 60.f;
    mCounterPane->TextSupport().SetFontColor(lastMinute ? gpTweakGuiColors->GetX6b8()
                                                        : gpTweakGuiColors->GetHudCounterFill());
    mCounterPane->TextSupport().SetOutlineColor(lastMinute ? gpTweakGuiColors->GetX6c8()
                                                           : gpTweakGuiColors->GetHudCounterOutline());
    if (lastMinute) {
      mCounterGlowModel->SetIsVisible(true);
      CColor4f color = mCounterGlowModel->GetColor();
      mCounterGlowTime += dt;
      color.SetAlpha(CMath::FastSinR(mCounterGlowTime * 6.2831855f + -1.5707964f) * 0.5f + 0.5f);
      mCounterGlowModel->SetColor(color);
    } else {
      mCounterGlowModel->SetIsVisible(false);
    }
  } else {
    mCounterPane->SetIsVisible(false);
    mCounterAlpha = 0.f;
    mCounterGlowTime = 0.f;
  }
  mLoadedBaseHudFrame->Update(dt);
  if (mLoadedSelectedHud != nullptr) {
    mLoadedSelectedHud->Update(dt);
  }
  if (mBossEnergyInterface.get() != nullptr) {
    mBossEnergyInterface->Update(dt, mEnergyCursorAlpha);
  }
  if (mEnergyInterface.get() != nullptr) {
    mEnergyInterface->Update(dt, mEnergyLowPulse, mEnergyCursorAlpha);
  }
  if (mThreatInterface.get() != nullptr) {
    mThreatInterface->Update(dt);
  }
  if (mMissileInterface.get() != nullptr) {
    mMissileInterface->Update(dt, mgr);
  }
  if (mFreeLookInterface.get() != nullptr) {
    mFreeLookInterface->Update(dt);
  }
  if (mHelmetInterface.get() != nullptr) {
    mHelmetInterface->Update(dt);
  }
  if (scanState == CPlayerMP1::kSS_NotScanning) {
    mVisorBeamMenuAlpha = rstl::min_val(doubleTime + mVisorBeamMenuAlpha, 1.f);
  } else {
    mVisorBeamMenuAlpha = rstl::max_val(mVisorBeamMenuAlpha - doubleTime, 0.f);
  }
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  float beamAlpha = 0.f;
  if (state.GetCurrentVisor() == CPlayerStateMP1::kPV_Scan) {
    if (state.GetTransitioningVisor() != CPlayerStateMP1::kPV_Scan) {
      beamAlpha = 1.f - state.GetVisorTransitionFactor();
    }
  } else if (state.GetTransitioningVisor() == CPlayerStateMP1::kPV_Scan) {
    beamAlpha = state.GetVisorTransitionFactor();
  } else {
    beamAlpha = 1.f;
  }
  const bool switched = gpGameState->GetGameOptions().GetIsSwitchVisorBeamControls(
      gpGameState->GetGameOptions().GetCurrentControllerScheme());
  if (mVisorMenu.get() != nullptr) {
    if (switched) {
      mVisorMenu->SetAlpha(beamAlpha * mVisorMenuCursorAlpha, mVisorBeamMenuAlpha * mBeamMenuCursorAlpha);
    } else {
      const float alpha = mVisorBeamMenuAlpha * mVisorMenuCursorAlpha;
      mVisorMenu->SetAlpha(alpha, alpha);
    }
    mVisorMenu->Update(dt, false);
  }
  if (mBeamMenu.get() != nullptr) {
    if (switched) {
      mBeamMenu->SetAlpha(mVisorBeamMenuAlpha * mBeamMenuCursorAlpha, beamAlpha * mVisorMenuCursorAlpha);
    } else {
      const float alpha = beamAlpha * mBeamMenuCursorAlpha;
      mBeamMenu->SetAlpha(alpha, alpha);
    }
    mBeamMenu->Update(dt, false);
  }
  UpdateHelmetFactor(dt, mgr);
}

void CSamusHudMP1::InitializeFrameGlueMutable(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float lastTankEnergy = fmodf(mPlayerHealth, CPlayerStateMP1::GetEnergyTankCapacity());
  const int tanksFilled = static_cast< int >(mPlayerHealth / CPlayerStateMP1::GetEnergyTankCapacity());
  const CPlayerMP1& player = *logic.GetPlayer();
  const float charge = player.GetPlayerGun()->GetChargePercentage();
  const bool missilesActive = player.GetPlayerGun()->GetMissileMode() == CPlayerGunMP1::kMM_Active;
  const bool lockedOn = player.GetOrbitTargetId() != kInvalidUniqueId;
  switch (mNextState) {
  case kHS_Combat:
    mBossEnergyInterface.reset(NEW CHudEnergyInterfaceEnemyMP1(*mLoadedSelectedHud));
    mEnergyInterface.reset(NEW CHudEnergyInterfaceGenericMP1(*mLoadedSelectedHud, lastTankEnergy, mTotalEnergyTanks,
                                                         tanksFilled, mEnergyLow, NHudMP1::kHT_Combat));
    if (mThreatInterface.get() == nullptr) {
      mThreatInterface.reset(NEW CHudThreatInterfaceGenericMP1(*mLoadedSelectedHud, 9999.f, NHudMP1::kHT_Combat));
    } else {
      mThreatInterface->SetIsVisibleGame(true);
    }
    if (mMissileInterface.get() == nullptr) {
      mMissileInterface.reset(NEW CHudMissileInterfaceGenericMP1(*mLoadedSelectedHud, mMissileCapacity, mMissileAmount, charge,
                                             missilesActive, NHudMP1::kHT_Combat, mgr));
    } else {
      mMissileInterface->SetIsVisibleGame(true, mgr);
    }
    if (mFreeLookInterface.get() == nullptr) {
      mFreeLookInterface.reset(NEW CHudFreeLookInterfaceGenericMP1(*mLoadedSelectedHud, NHudMP1::kHT_Combat, mInFreeLook,
                                                               x138_2_, lockedOn));
    } else {
      mFreeLookInterface->SetIsVisibleGame(true);
    }
    if (mDecoInterface.get() == nullptr) {
      mDecoInterface.reset(NEW CHudDecoInterfaceCombatMP1(*mLoadedSelectedHud));
    } else {
      mDecoInterface->SetIsVisibleGame(true);
    }
    mRadarInterface->SetIsVisibleGame(true);
    mVisorMenu->SetIsVisibleGame(true);
    mBeamMenu->SetIsVisibleGame(true);
    UpdateEnergy(0.f, mgr, true);
    break;
  case kHS_XRay:
    mBossEnergyInterface.reset(NEW CHudEnergyInterfaceEnemyMP1(*mLoadedSelectedHud));
    mEnergyInterface.reset(NEW CHudEnergyInterfaceGenericMP1(*mLoadedSelectedHud, lastTankEnergy, mTotalEnergyTanks,
                                                         tanksFilled, mEnergyLow, NHudMP1::kHT_XRay));
    mThreatInterface.reset(NEW CHudThreatInterfaceGenericMP1(*mLoadedSelectedHud, 9999.f, NHudMP1::kHT_XRay));
    mMissileInterface.reset(NEW CHudMissileInterfaceGenericMP1(*mLoadedSelectedHud, mMissileCapacity, mMissileAmount, charge,
                                           missilesActive, NHudMP1::kHT_XRay, mgr));
    mFreeLookInterface.reset(NEW CHudFreeLookInterfaceXRayMP1(*mLoadedSelectedHud, mInFreeLook, x138_2_, lockedOn));
    mDecoInterface.reset(NEW CHudDecoInterfaceXRayMP1(*mLoadedSelectedHud));
    mVisorMenu->SetIsVisibleGame(true);
    mBeamMenu->SetIsVisibleGame(true);
    UpdateEnergy(0.f, mgr, true);
    break;
  case kHS_Thermal:
    mBossEnergyInterface.reset(NEW CHudEnergyInterfaceEnemyMP1(*mLoadedSelectedHud));
    mEnergyInterface.reset(NEW CHudEnergyInterfaceGenericMP1(*mLoadedSelectedHud, lastTankEnergy, mTotalEnergyTanks,
                                                         tanksFilled, mEnergyLow, NHudMP1::kHT_Thermal));
    mThreatInterface.reset(NEW CHudThreatInterfaceGenericMP1(*mLoadedSelectedHud, 9999.f, NHudMP1::kHT_Thermal));
    mMissileInterface.reset(NEW CHudMissileInterfaceGenericMP1(*mLoadedSelectedHud, mMissileCapacity, mMissileAmount, charge,
                                           missilesActive, NHudMP1::kHT_Thermal, mgr));
    mFreeLookInterface.reset(NEW CHudFreeLookInterfaceGenericMP1(*mLoadedSelectedHud, NHudMP1::kHT_Thermal, mInFreeLook,
                                                             x138_2_, lockedOn));
    mDecoInterface.reset(NEW CHudDecoInterfaceThermalMP1(*mLoadedSelectedHud));
    mVisorMenu->SetIsVisibleGame(true);
    mBeamMenu->SetIsVisibleGame(true);
    UpdateEnergy(0.f, mgr, true);
    break;
  case kHS_Scan:
    mBossEnergyInterface.reset();
    mEnergyInterface.reset(NEW CHudEnergyInterfaceGenericMP1(*mLoadedSelectedHud, lastTankEnergy, mTotalEnergyTanks,
                                                         tanksFilled, mEnergyLow, NHudMP1::kHT_Scan));
    mThreatInterface.reset();
    mMissileInterface.reset();
    mFreeLookInterface.reset(NEW CHudFreeLookInterfaceGenericMP1(*mLoadedSelectedHud, NHudMP1::kHT_Scan, mInFreeLook,
                                                             x138_2_, lockedOn));
    mDecoInterface.reset(NEW CHudDecoInterfaceScanMP1(mgr, *mLoadedSelectedHud));
    mVisorMenu->SetIsVisibleGame(true);
    mBeamMenu->SetIsVisibleGame(true);
    UpdateEnergy(0.f, mgr, true);
    break;
  case kHS_Ball: {
    const CPlayerStateMP1& state = *logic.GetPlayerState();
    const CPlayerGunMP1& gun = *logic.GetPlayer()->GetPlayerGun();
    const int powerBombs = state.GetItemAmount(CPlayerStateMP1::kIT_PowerBombs);
    const int capacity = state.GetItemCapacity(CPlayerStateMP1::kIT_PowerBombs);
    const int bombs = gun.IsBombReady() ? gun.GetBombsPending() : 0;
    const bool hasBombs = state.HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs);
    const bool powerBombReady =
        gun.IsPowerBombReady() && logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Morphed;
    mBossEnergyInterface.reset();
    mBallInterface.reset(NEW CHudBallInterfaceMP1(*mLoadedSelectedHud, powerBombs, capacity, bombs, powerBombReady, hasBombs));
    mEnergyInterface.reset(NEW CHudEnergyInterfaceGenericMP1(*mLoadedSelectedHud, lastTankEnergy, mTotalEnergyTanks,
                                                         tanksFilled, mEnergyLow, NHudMP1::kHT_Ball));
    mThreatInterface.reset();
    mMissileInterface.reset();
    mFreeLookInterface.reset();
    mDecoInterface.reset();
    mDamageLight = nullptr;
    UpdateEnergy(0.f, mgr, true);
    break;
  }
  case kHS_None:
    UninitializeFrameGlueMutable();
    break;
  }
}
