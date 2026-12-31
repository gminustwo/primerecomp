#include "MetroidPrime/Player/CPlayerVisorMP1.hpp"

#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox2f.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/Factories/CScannableObjectInfoMP1.hpp"
#include "MetroidPrime/HUD/CTargetingManagerMP1.hpp"
#include "MetroidPrime/HUD/NGuiReticlesMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakPlayerMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"

using NCameraFilterMP1::CCameraBlurPass;
using NCameraFilterMP1::CCameraFilterPass;
using NCameraFilterMP1::SRadialGradientColorData;
using NMP1AudioUtils::CSfxManager;

static constexpr CColor4f kWhite(1.f, 1.f, 1.f, 1.f);

static const float kXRayBlur = 36.f;
static const uchar kFullVolume = 127;

// The icons differ for two of the kinds of color blindness.
static inline bool needs_color_assist_icons() {
  const uint mode = gpGameState->GetGameOptions().GetColorAssistMode();
  return mode - 1 < 2;
}

static inline float smooth_between(float from, float to, float t) {
  return t * (t * (3.f - 2.f * t)) * (to - from) + from;
}

static inline CMatrix3f build_scale(float scale) {
  return CMatrix3f(scale, 0.f, 0.f, 0.f, scale, 0.f, 0.f, 0.f, scale);
}

CPlayerVisorMP1::CPlayerVisorMP1(const CStateManager& mgr)
: mIconsLoaded(false)
, mCurrentVisor(CPlayerStateMP1::kPV_Combat)
, mNextVisor(CPlayerStateMP1::kPV_Combat)
, mVisorSfxVolume(kFullVolume)
, mVisorTransitioning(false)
, x29_1_(false)
, mColorAssistIcons(needs_color_assist_icons())
, mScanTimer(0.f)
, mScanDimInterp(1.f)
, mPrevState(kSWS_NotInScanVisor)
, mNextState(kSWS_NotInScanVisor)
, mWindowInterpDuration(0.f)
, mWindowInterpTimer(0.f)
, mScanMagInterp(1.f)
, mViewport(CMatrix4f::skIdentity)
, mVisorLoopSfx(CAudioHandle::NullHandle())
, mScanningLoopSfx(CAudioHandle::NullHandle())
, mViewportScaleX(1.f)
, mViewportScaleY(1.f)
, x144_(0)
, mScanTargets(64, SScanObjectIndicatorInfo(kInvalidUniqueId, 0.f, 0.f))
, mXrayPalette(gpResourceStore->GetObj("TXTR_STUB"))
, mScanFrameColorInterp(0.f)
, mScanFrameColorImpulseInterp(0.f) {
  CAABox2f screen(0.f, 0.f, 1.f, 1.f);
  mViewport = NRenderUtilMPT::BuildOrthoViewport(true, -1.f, 1.f, screen);
  mScanWindowSizes.push_back(CVector2f::skZeroVector);
  mScanWindowSizes.push_back(
      CVector2f(gpTweakGui->GetScanWindowActiveWidth(), gpTweakGui->GetScanWindowActiveHeight()));
  mScanWindowSizes.push_back(
      CVector2f(gpTweakGui->GetScanWindowActiveWidth(), gpTweakGui->GetScanWindowActiveHeight()));
  mXrayPalette.Lock();
}

CPlayerVisorMP1::~CPlayerVisorMP1() {
  mVisorLoopSfx.Stop();
  mScanningLoopSfx.Stop();
}

float CPlayerVisorMP1::GetDesiredViewportScaleX(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Combat
             ? 1.f
             : mViewportScaleX;
}

float CPlayerVisorMP1::GetDesiredViewportScaleY(const CStateManager& mgr) const {
  return GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Combat
             ? 1.f
             : mViewportScaleY;
}

CColor4f CPlayerVisorMP1::GetScanWindowColor(const CStateManager& mgr) const {
  const float transition = GameLogicMP1(mgr).GetPlayerState()->GetVisorTransitionFactor();
  const float start = gpTweakGui->GetScanSidesStartTime();
  const float duration = gpTweakGui->GetScanSidesDuration();
  float t;
  if (mNextState == kSWS_Scan) {
    t = 1.f - (duration > mWindowInterpTimer ? 0.f : (mWindowInterpTimer - duration) / start);
  } else {
    t = start < mWindowInterpTimer ? 1.f : mWindowInterpTimer / start;
  }
  const float alpha =
      transition * (mScanMagInterp * (1.f - t) + t * gpTweakGui->GetScanWindowScanningAspect());
  const CColor4f frame = CColor4f::Lerp(gpTweakGuiColors->GetScanFrameInactiveColor(),
                                        gpTweakGuiColors->GetScanFrameActiveColor(),
                                        mScanFrameColorInterp);
  return CColor4f::Add(CColor4f(frame.GetRed(), frame.GetGreen(), frame.GetBlue(), alpha),
                       CColor4f::Scale(gpTweakGuiColors->GetScanFrameImpulseColor(),
                                       mScanFrameColorImpulseInterp));
}

bool CPlayerVisorMP1::BuildSceneNodeProxy(IObjectStore& store, const CObjectId& area,
                                          const rstl::ncrc_ptr< CSceneProxy >& scene,
                                          const char* name,
                                          rstl::ncrc_ptr< CGuiModelSceneNodeProxy >& node) {
  if (node) {
    return true;
  }
  const CToken model = store.GetObj(name);
  const CGuiModelCreateData data(CRenderSceneNodeCreateData(name), &store,
                                 model.GetObjectTag().GetId(), area);
  node = NSceneNodeProxy::make_scene_node_proxy_ptr(
      CGuiModelSceneNodeProxy::Build(scene, data, CTransform4f::skIdentity, true));
  if (!node) {
    return false;
  }
  node->Set92(10);
  return true;
}

void CPlayerVisorMP1::BeginTransitionOut() {
  if (!(mVisorLoopSfx == CAudioHandle::NullHandle())) {
    mVisorLoopSfx.Stop();
    mVisorLoopSfx = CAudioHandle::NullHandle();
  }
  switch (mCurrentVisor) {
  case CPlayerStateMP1::kPV_Scan:
    if (!(mScanningLoopSfx == CAudioHandle::NullHandle())) {
      mScanningLoopSfx.Stop();
    }
    break;
  case CPlayerStateMP1::kPV_XRay:
  case CPlayerStateMP1::kPV_Thermal:
    break;
  default:
    return;
  }
  if (mNextVisor == CPlayerStateMP1::kPV_Combat) {
    CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visoroff_00_oneshot, mVisorSfxVolume, 0x40, true,
                          0x7f, false, 0);
  }
}

void CPlayerVisorMP1::FinishTransitionOut(const CStateManager& mgr) {
  switch (mCurrentVisor) {
  case CPlayerStateMP1::kPV_XRay:
    mXrayBlur.DisableBlur(0.f);
    mViewportScaleX = 1.f;
    mViewportScaleY = 1.f;
    break;
  case CPlayerStateMP1::kPV_Scan:
    mScanDim.DisableFilter(0.f);
    mNextState = kSWS_NotInScanVisor;
    mPrevState = kSWS_NotInScanVisor;
    break;
  case CPlayerStateMP1::kPV_Thermal:
    mXrayBlur.DisableBlur(0.f);
    break;
  default:
    break;
  }
}

void CPlayerVisorMP1::BeginTransitionIn(const CStateManager& mgr) {
  switch (mCurrentVisor) {
  case CPlayerStateMP1::kPV_XRay:
    mXrayBlur.SetBlur(CCameraBlurPass::kBT_XRay, 0.f, 0.f);
    mViewportScaleX = CCameraBlurPass::skXRayViewportScaleX;
    mViewportScaleY = CCameraBlurPass::skXRayViewportScaleY;
    CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visoron_00_oneshot, mVisorSfxVolume, 0x40, true,
                          0x7f, false, 0);
    break;
  case CPlayerStateMP1::kPV_Scan:
    CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visoron_00_oneshot, mVisorSfxVolume, 0x40, true,
                          0x7f, false, 0);
    mScanDim.SetFilter(CCameraFilterPass::kFT_Multiply, CCameraFilterPass::kFS_Fullscreen, 0.f,
                       kWhite, rstl::optional_object< CToken >(),
                       rstl::optional_object< SRadialGradientColorData >());
    break;
  case CPlayerStateMP1::kPV_Thermal:
    CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visoron_00_oneshot, mVisorSfxVolume, 0x40, true,
                          0x7f, false, 0);
    break;
  default:
    break;
  }
}

void CPlayerVisorMP1::FinishTransitionIn() {
  switch (mCurrentVisor) {
  case CPlayerStateMP1::kPV_Combat:
    mXrayBlur.DisableBlur(0.f);
    break;
  case CPlayerStateMP1::kPV_XRay:
    mXrayBlur.SetBlur(CCameraBlurPass::kBT_XRay, kXRayBlur, 0.f);
    if (mVisorLoopSfx == CAudioHandle::NullHandle()) {
      mVisorLoopSfx = CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visor_lp_00_looped,
                                            mVisorSfxVolume, 0x40, true, 0x8f, true, 0);
    }
    break;
  case CPlayerStateMP1::kPV_Scan:
    mScanDim.SetFilter(CCameraFilterPass::kFT_Multiply, CCameraFilterPass::kFS_Fullscreen, 0.f,
                       CColor4f::Lerp(gpTweakGuiColors->GetScanVisorScreenDimColor(),
                                      gpTweakGuiColors->GetScanVisorHudLightMultiply(),
                                      mScanDimInterp),
                       rstl::optional_object< CToken >(),
                       rstl::optional_object< SRadialGradientColorData >());
    if (mVisorLoopSfx == CAudioHandle::NullHandle()) {
      mVisorLoopSfx = CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visor_lp_02_looped,
                                            mVisorSfxVolume, 0x40, true, 0x8f, true, 0);
    }
    break;
  case CPlayerStateMP1::kPV_Thermal:
    if (mVisorLoopSfx == CAudioHandle::NullHandle()) {
      mVisorLoopSfx = CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_visor_lp_01_looped,
                                            mVisorSfxVolume, 0x40, true, 0x8f, true, 0);
    }
    break;
  }
}

void CPlayerVisorMP1::UpdateCurrentVisor(float transitionFactor) {
  switch (mCurrentVisor) {
  case CPlayerStateMP1::kPV_XRay:
    mXrayBlur.SetBlur(CCameraBlurPass::kBT_XRay, transitionFactor * kXRayBlur, 0.f);
    break;
  case CPlayerStateMP1::kPV_Scan:
    mScanDim.SetFilter(CCameraFilterPass::kFT_Multiply, CCameraFilterPass::kFS_Fullscreen, 0.f,
                       CColor4f::Lerp(gpTweakGuiColors->GetScanVisorHudLightMultiply(), kWhite,
                                      1.f - transitionFactor),
                       rstl::optional_object< CToken >(),
                       rstl::optional_object< SRadialGradientColorData >());
    break;
  default:
    break;
  }
}

void CPlayerVisorMP1::Update(float dt, CStateManager& mgr) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mXrayBlur.Update(dt);
  const CPlayerStateMP1& state = *logic.GetPlayerState();
  const CPlayerStateMP1::EPlayerVisorMP1 activeVisor = state.GetActiveVisor(mgr);
  const CPlayerStateMP1::EPlayerVisorMP1 currentVisor = state.GetCurrentVisor();
  const CPlayerStateMP1::EPlayerVisorMP1 nextVisor = state.GetTransitioningVisor();
  const CPlayerMP1::EPlayerScanState scanState = logic.GetPlayer()->GetPlayerScanState();
  const bool transitioning = state.GetIsVisorTransitioning();
  UpdateScanWindow(dt, mgr);
  if (nextVisor != mNextVisor) {
    mNextVisor = nextVisor;
  }
  if (scanState == CPlayerMP1::kSS_ScanComplete) {
    mScanDimInterp = CMath::NeonMax(mScanDimInterp - 2.f * dt, 0.f);
  } else {
    mScanDimInterp = CMath::NeonMin(mScanDimInterp + 2.f * dt, 1.f);
  }
  if (transitioning) {
    if (!mVisorTransitioning) {
      BeginTransitionOut();
    }
    if (currentVisor != mCurrentVisor) {
      FinishTransitionOut(mgr);
      mCurrentVisor = currentVisor;
      BeginTransitionIn(mgr);
    }
    UpdateCurrentVisor(state.GetVisorTransitionFactor());
  } else if (mVisorTransitioning) {
    FinishTransitionIn();
  } else if (currentVisor == CPlayerStateMP1::kPV_XRay) {
    logic.SetXRayBlurAmount(mXrayBlur.GetCurAmount());
  } else if (currentVisor == CPlayerStateMP1::kPV_Scan) {
    mScanDim.SetFilter(CCameraFilterPass::kFT_Multiply, CCameraFilterPass::kFS_Fullscreen, 0.f,
                       CColor4f::Lerp(gpTweakGuiColors->GetScanVisorScreenDimColor(),
                                      gpTweakGuiColors->GetScanVisorHudLightMultiply(),
                                      mScanDimInterp),
                       rstl::optional_object< CToken >(),
                       rstl::optional_object< SRadialGradientColorData >());
  }
  mVisorTransitioning = transitioning;
  // Silent while another visor is shown than the player has on.
  const uchar volume = activeVisor == mCurrentVisor ? kFullVolume : 0;
  if (mVisorSfxVolume != volume) {
    mVisorSfxVolume = volume;
    mVisorLoopSfx.SetVolume(NMP1AudioUtils::ConvertVolume(volume));
    mScanningLoopSfx.SetVolume(NMP1AudioUtils::ConvertVolume(mVisorSfxVolume));
  }
}

void CPlayerVisorMP1::UpdateScanWindow(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  UpdateScanObjectIndicators(mgr, dt);
  const CPlayerMP1& player = *logic.GetPlayer();
  const float scanTimer = player.GetScanTimer();
  if (player.GetPlayerScanState() == CPlayerMP1::kSS_Scanning) {
    if (mScanningLoopSfx == CAudioHandle::NullHandle()) {
      mScanningLoopSfx = CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_download_lp_00_looped,
                                               mVisorSfxVolume, 0x40, true, 0x7f, true, 0);
    }
    mScanningLoopSfx.SetPanTime(player.GetCurScanTime());
  } else {
    mScanningLoopSfx.Stop();
    mScanningLoopSfx = CAudioHandle::NullHandle();
  }
  mScanTimer = scanTimer;

  const EScanWindowState desired = GetDesiredScanWindowState(mgr);
  switch (mNextState) {
  case kSWS_NotInScanVisor:
    if (desired != kSWS_NotInScanVisor) {
      mPrevState = kSWS_NotInScanVisor;
      mNextState = desired;
      mWindowInterpDuration =
          desired == kSWS_Scan ? gpTweakGui->GetScanSidesEndTime() - mWindowInterpTimer : 0.f;
      mWindowInterpTimer = mWindowInterpDuration;
    }
    break;
  case kSWS_Idle:
    if (desired != kSWS_Idle) {
      mPrevState = kSWS_Idle;
      mNextState = desired;
      mWindowInterpDuration =
          desired == kSWS_Scan ? gpTweakGui->GetScanSidesEndTime() - mWindowInterpTimer : 0.f;
      mWindowInterpTimer = mWindowInterpDuration;
      if (desired == kSWS_Scan) {
        CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_scanon_00_oneshot, mVisorSfxVolume, 0x40,
                              true, 0x7f, false, 0);
      }
    }
    break;
  case kSWS_Scan:
    if (desired != kSWS_Scan) {
      mPrevState = kSWS_Scan;
      mNextState = desired;
      mWindowInterpDuration =
          desired == kSWS_Idle ? gpTweakGui->GetScanSidesEndTime() - mWindowInterpTimer : 0.f;
      mWindowInterpTimer = mWindowInterpDuration;
      if (logic.GetPlayerState()->GetVisorTransitionFactor() == 1.f) {
        CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_scanoff_00_oneshot, mVisorSfxVolume, 0x40,
                              true, 0x7f, false, 0);
      }
    }
    break;
  }

  if (mPrevState != mNextState) {
    mWindowInterpTimer = CMath::NeonMax(mWindowInterpTimer - dt, 0.f);
    if (mWindowInterpTimer == 0.f) {
      mPrevState = mNextState;
    }
  }
}

void CPlayerVisorMP1::Draw(const CStateManager& mgr, const CTargetingManagerMP1* targeting) const {
  if (!mIconsLoaded) {
    return;
  }
  switch (GameLogicMP1(mgr).GetPlayerState()->GetActiveVisor(mgr)) {
  case CPlayerStateMP1::kPV_XRay:
    DrawXRayEffect(mgr);
    break;
  case CPlayerStateMP1::kPV_Thermal:
    DrawThermalEffect(mgr);
    break;
  case CPlayerStateMP1::kPV_Scan:
    DrawScanEffect(mgr, targeting);
    break;
  default:
    break;
  }
}

void CPlayerVisorMP1::DrawXRayEffect(const CStateManager& mgr) const {}

void CPlayerVisorMP1::DrawThermalEffect(const CStateManager& mgr) const {}

void CPlayerVisorMP1::DrawScanEffect(const CStateManager& mgr,
                                     const CTargetingManagerMP1* targeting) const {
  if (!mIconsLoaded) {
    return;
  }
  DrawScanObjectIndicators(mgr);
  if (targeting != nullptr) {
    targeting->Draw(mgr, false);
  }
}

void CPlayerVisorMP1::Touch(IObjectStore& store, const CObjectId& area,
                            const rstl::ncrc_ptr< CSceneProxy >& scene) {
  const bool colorAssist = needs_color_assist_icons();
  if (mIconsLoaded && colorAssist == mColorAssistIcons) {
    return;
  }
  mScanIconNoncritical = rstl::ncrc_ptr< CGuiModelSceneNodeProxy >();
  mScanIconCritical = rstl::ncrc_ptr< CGuiModelSceneNodeProxy >();
  const char* const critical = colorAssist ? "CMDL_ScanIconCriticalCA" : "CMDL_ScanIconCritical";
  const bool noncriticalLoaded = BuildSceneNodeProxy(
      store, area, scene, colorAssist ? "CMDL_ScanIconNoncriticalCA" : "CMDL_ScanIconNoncritical",
      mScanIconNoncritical);
  const bool criticalLoaded = BuildSceneNodeProxy(store, area, scene, critical, mScanIconCritical);
  mIconsLoaded = noncriticalLoaded && criticalLoaded;
  mColorAssistIcons = colorAssist;
}

void CPlayerVisorMP1::DrawScanObjectIndicators(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGuiRenderCommandState& state = *logic.GuiRenderCommandState();
  const CTransform4f cameraXf = logic.GetCameraManager()->GetCurrentCameraTransform(mgr);
  const CMatrix3f cameraRotation = cameraXf.BuildMatrix3f();
  const CVector3f cameraPosition = cameraXf.GetColumn(3);
  for (int i = 0; i < mScanTargets.size(); ++i) {
    const SScanObjectIndicatorInfo& target = mScanTargets[i];
    if (target.mTimer == 0.f) {
      continue;
    }
    const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(target.mObjectId));
    if (actor == nullptr || !actor->IsScannable()) {
      continue;
    }
    const CScannableObjectInfoMP1* const info = actor->GetScannableObjectInfo();
    const bool important = info->IsImportant();
    CGuiModelSceneNodeProxy* const model = (important ? mScanIconCritical : mScanIconNoncritical).get();
    const CColor4f& dimColor = important ? gpTweakGuiColors->GetScanIconCriticalDimColor()
                                         : gpTweakGuiColors->GetScanIconNoncriticalDimColor();
    const CColor4f& color = important ? gpTweakGuiColors->GetScanIconCriticalColor()
                                      : gpTweakGuiColors->GetScanIconNoncriticalColor();
    // The icon shakes with the camera, so that it stays where it is on the screen.
    const CVector3f indicator = actor->GetScanObjectIndicatorPosition(mgr);
    const CCameraManagerMP1& cameras = *logic.GetCameraManager();
    const CVector3f position =
        indicator + cameras.GetCurrentCamera(mgr).GetTransform().Rotate(cameras.GetShakeOffset());
    const float scale = NGuiReticlesMP1::calculate_clamped_scale(
        position, 1.f, gpTweakTargeting->mScanTargetClampMin, gpTweakTargeting->mScanTargetClampMax, mgr);
    const CTransform4f xf(build_scale(scale * smooth_between(0.8f, 1.f, target.mVisibility)) *
                              cameraRotation,
                          position);
    const float distance = (position - cameraPosition).Magnitude();
    if (distance < gpTweakPlayer->GetScanMaxTargetDistance()) {
      const float nearRange = gpTweakPlayer->GetScanningRange();
      const float farRange = gpTweakPlayer->GetScanMaxLockDistance() - nearRange;
      float nearness = 1.f;
      if (!(farRange <= 0.f)) {
        nearness = CMath::FastMin(CMath::FastMax(0.f, 1.f - (distance - nearRange) / farRange), 1.f);
      }
      const CColor4f iconColor = CColor4f::Lerp(color, dimColor, target.mInRangeTimer);
      const float timer = target.mTimer;
      float fade = 0.25f;
      if (logic.GetPlayerState()->GetScanFraction(info->GetScannableObjectId()) != 1.f) {
        fade = target.mObjectId == logic.GetPlayer()->GetOrbitTargetId()
                   ? mScanDimInterp * 0.75f + 0.25f
                   : 1.f;
      }
      const float visibility = smooth_between(0.f, 1.f, target.mVisibility);
      if (visibility > 0.f) {
        static const CModelFlagsMPT::TFlags skFlags(1 << 9);
        const CColor4f shown(iconColor.GetRed(), iconColor.GetGreen(), iconColor.GetBlue(),
                             iconColor.GetAlpha() * (nearness * (timer * fade) * visibility));
        model->QueueRenderPreVisorGUI(state, xf,
                                      CModelFlagsMPT::AlphaBlended(shown)
                                          .DepthCompareUpdate(false, false)
                                          .WithOtherFlags(skFlags));
      }
    }
  }
}

CPlayerVisorMP1::EScanWindowState
CPlayerVisorMP1::GetDesiredScanWindowState(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (logic.GetPlayerState()->GetCurrentVisor() != CPlayerStateMP1::kPV_Scan) {
    return kSWS_NotInScanVisor;
  }
  const CPlayerMP1::EPlayerScanState scanState = logic.GetPlayer()->GetPlayerScanState();
  return scanState == CPlayerMP1::kSS_Scanning || scanState == CPlayerMP1::kSS_ScanComplete
             ? kSWS_Scan
             : kSWS_Idle;
}

void CPlayerVisorMP1::UpdateScanObjectIndicators(const CStateManager& mgr, float dt) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float dt2 = 2.f * dt;
  bool anyInBox = false;
  for (SScanObjectIndicatorInfo& target : mScanTargets) {
    target.mTimer = CMath::NeonMax(target.mTimer - dt, 0.f);
    if (logic.GetPlayer()->IsInScannableRange(target.mObjectId, mgr)) {
      target.mInRangeTimer = CMath::NeonMax(target.mInRangeTimer - dt2, 0.f);
    } else {
      target.mInRangeTimer = CMath::NeonMin(target.mInRangeTimer + dt2, 1.f);
    }
    if (const CActorMP1* const actor =
            TCastToConstPtr< CActorMP1 >(logic.GetObjectById(target.mObjectId))) {
      const CPlayerMP1& player = *logic.GetPlayer();
      const CVector3f screenPos = mgr.DisplayManager()->ConvertToNormalizedSpace(
          mgr, actor->GetScanObjectIndicatorPosition(mgr));
      const bool inBox = player.WithinOrbitScreenBox(screenPos, player.GetOrbitZoneMode(),
                                                     player.GetOrbitZoneType(), mgr);
      const bool visible = inBox && player.IsScanOrGrapplePointVisibleToRender(actor->GetUniqueId());
      target.mVisibility = CMath::FastMin(
          CMath::FastMax(0.f, target.mVisibility + (inBox && visible ? dt * 3.f : dt * -3.f)), 1.f);
      if (inBox != target.mInBox) {
        target.mInBox = inBox;
        if (inBox) {
          mScanFrameColorImpulseInterp = 1.f;
        }
      }
      anyInBox |= inBox;
    }
  }
  if (anyInBox) {
    mScanFrameColorInterp = CMath::NeonMin(mScanFrameColorInterp + dt2, 1.f);
  } else {
    mScanFrameColorInterp = CMath::NeonMax(mScanFrameColorInterp - dt2, 0.f);
  }
  mScanFrameColorImpulseInterp = CMath::NeonMax(mScanFrameColorImpulseInterp - dt, 0.f);

  const CPlayerMP1& player = *logic.GetPlayer();
  const TAreaId playerArea = player.GetAreaId();
  for (const TUniqueId& id : player.GetNearbyOrbitObjects()) {
    const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id));
    if (actor == nullptr) {
      continue;
    }
    if (actor->GetAreaId() != playerArea &&
        actor->GetArea()->GetRoomType() != NGameArea::kRT_Zone) {
      continue;
    }
    if (!actor->IsScannable()) {
      continue;
    }
    const int cached = FindCachedInactiveScanTarget(id);
    if (cached != -1) {
      SScanObjectIndicatorInfo& target = mScanTargets[cached];
      target.mTimer = CMath::NeonMin(target.mTimer + dt2, 1.f);
    } else {
      const int empty = FindEmptyInactiveScanTarget();
      if (empty != -1) {
        mScanTargets[empty] = SScanObjectIndicatorInfo(id, dt + 1.1920929e-07f, 1.f);
      }
    }
  }
}

int CPlayerVisorMP1::FindCachedInactiveScanTarget(TUniqueId id) const {
  for (int i = 0; i < mScanTargets.size(); ++i) {
    if (mScanTargets[i].mObjectId == id && mScanTargets[i].mTimer > 0.f) {
      return i;
    }
  }
  return -1;
}

int CPlayerVisorMP1::FindEmptyInactiveScanTarget() const {
  for (int i = 0; i < mScanTargets.size(); ++i) {
    if (mScanTargets[i].mTimer == 0.f) {
      return i;
    }
  }
  return -1;
}
