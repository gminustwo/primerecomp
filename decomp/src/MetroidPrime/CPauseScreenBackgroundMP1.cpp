#include "MetroidPrime/CPauseScreenBackgroundMP1.hpp"

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CGraphicsTextureSampler.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CStreamedGeometrySceneNodeMPTProxy.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"

using NCameraFilterMP1::CCameraBlurPass;
using NCameraFilterMP1::CCameraFilterPass;

namespace {
const CVector2f skCorners[4] = {CVector2f(0.f, 1.f), CVector2f(0.f, 0.f), CVector2f(1.f, 1.f),
                                CVector2f(1.f, 0.f)};
const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
const float kDisableTime = 0.0625f;

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}
} // namespace

CPauseScreenBackgroundMP1::CPauseScreenBackgroundMP1()
: mMapLightQuarter(gpResourceStore->GetObj("TXTR_MapLightQuarter"))
, mState(kPS_InGame)
, mNextState(kPS_InGame)
, mBlurAmount(0.f)
, mDisableTime(0.f)
, mBlurring(false)
, mGameDraw(true) {
  mMapLightQuarter.Lock();
}

CPauseScreenBackgroundMP1::~CPauseScreenBackgroundMP1() {}

void CPauseScreenBackgroundMP1::OnNewInGameGuiState(NInGameGuiStatesMP1::EInGameGuiState state,
                                                    const CStateManager&, const CObjectId& sound) {
  switch (state) {
  case NInGameGuiStatesMP1::kIGGS_Zero:
  case NInGameGuiStatesMP1::kIGGS_InGame:
    BeginStateTransition(kPS_InGame, sound);
    break;
  case NInGameGuiStatesMP1::kIGGS_MapScreen:
    BeginStateTransition(kPS_MapScreen, sound);
    break;
  case NInGameGuiStatesMP1::kIGGS_PauseSaveGame:
    BeginStateTransition(kPS_SaveGame, sound);
    break;
  case NInGameGuiStatesMP1::kIGGS_PauseHUDMessage:
    BeginStateTransition(kPS_HUDMessage, sound);
    break;
  case NInGameGuiStatesMP1::kIGGS_PauseGame:
  case NInGameGuiStatesMP1::kIGGS_PauseLogBook:
    BeginStateTransition(kPS_Pause, sound);
    break;
  }
}

void CPauseScreenBackgroundMP1::BeginStateTransition(EPausedStates state, const CObjectId& sound) {
  if (mState == kPS_InGame && state != kPS_InGame) {
    NMP1AudioUtils::CSfxManager::SetChannel(NMP1AudioUtils::CSfxManager::kSC_PauseScreen);
    if (state == kPS_MapScreen) {
      play_sound(sound == CObjectId::Invalid() ? NMP1AudioSounds::SFXui_x_pause_00_oneshot : sound);
    } else if (state == kPS_HUDMessage) {
      play_sound(sound == CObjectId::Invalid() ? NMP1AudioSounds::SFXui_x_override_00_oneshot
                                               : sound);
    }
    mBlurAmount = 1.1920929e-7f;
    mDisableTime = 0.f;
  } else if (state == kPS_InGame && (mState != kPS_InGame || mNextState != kPS_InGame)) {
    NMP1AudioUtils::CSfxManager::SetChannel(NMP1AudioUtils::CSfxManager::kSC_Game);
    if (mState == kPS_HUDMessage) {
      play_sound(NMP1AudioSounds::SFXui_x_override_01_oneshot);
    } else if (mState == kPS_MapScreen) {
      play_sound(NMP1AudioSounds::SFXui_x_pause_01_oneshot);
    }
    mBlurAmount = -1.f;
    mDisableTime = 0.f;
  }
  mNextState = state;
}

void CPauseScreenBackgroundMP1::Update(float dt, const CStateManager&, bool canFinish) {
  if (mState == mNextState) {
    if (mDisableTime > 0.f) {
      mDisableTime -= dt;
      if (mDisableTime <= 0.f) {
        mBlur.DisableBlur(0.f);
        mDisableTime = 0.f;
        if (mState == kPS_InGame) {
          mGameDraw = true;
        }
      }
    }
    return;
  }

  if (mBlurAmount < 0.f) {
    mBlurAmount = CMath::NeonMin(dt * 2.f + mBlurAmount, 0.f);
  } else if (mBlurAmount > 0.f) {
    mBlurAmount = CMath::NeonMin(dt * 2.f + mBlurAmount, 1.f);
  }
  if (mBlurAmount == 0.f || mBlurAmount == 1.f) {
    TryCompleteStateTransition(canFinish);
  }
  if (mBlurAmount == 0.f && canFinish) {
    mBlur.SetBlur(CCameraBlurPass::kBT_Held, 0.f, 0.f);
    mDisableTime = kDisableTime;
  } else {
    mBlur.SetBlur(CCameraBlurPass::kBT_HiBlur, GetPauseFactor() * gpTweakGui->GetPauseBlurFactor(),
                  0.f);
    mBlurring = true;
  }
}

void CPauseScreenBackgroundMP1::TryCompleteStateTransition(bool canFinish) {
  if (mNextState == kPS_InGame && !canFinish) {
    return;
  }
  mState = mNextState;
  if (mState == kPS_InGame) {
    mGameDraw = true;
  }
}

void CPauseScreenBackgroundMP1::Draw(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  if (mBlur.GetCurType() == CCameraBlurPass::kBT_Held) {
    CCameraFilterPass::DrawFilter(
        mgr, 2, *logic.GetStreamedGeometry(), CCameraFilterPass::kFT_Multiply,
        CCameraFilterPass::kFS_ScaledQuarters, skWhite,
        rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >(),
        rstl::optional_object< CToken >(mMapLightQuarter), 0.f);
  } else if (mBlur.GetCurType() != CCameraBlurPass::kBT_NoBlur) {
    const float factor = GetPauseFactor();
    DrawGameCaptureFrameBuffer(mgr);
    mBlur.Draw(mgr);
    CCameraFilterPass::DrawFilter(
        mgr, 2, *logic.GetStreamedGeometry(), CCameraFilterPass::kFT_Multiply,
        CCameraFilterPass::kFS_ScaledQuarters,
        CColor4f::Lerp(skWhite, gpTweakGuiColors->GetPauseBlurFilterColor(), factor),
        rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >(),
        rstl::optional_object< CToken >(mMapLightQuarter), factor);
    CCameraFilterPass::DrawFilter(
        mgr, 4, *logic.GetStreamedGeometry(), CCameraFilterPass::kFT_Multiply,
        CCameraFilterPass::kFS_ScanLinesEven,
        CColor4f::Lerp(skWhite, CColor4f::FromBytes(0xc0, 0xc0, 0xc0, 0xff), factor),
        rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >(),
        rstl::optional_object< CToken >(), factor);
  }
  if (mBlurring) {
    mBlurring = false;
    mGameDraw = false;
  }
}

void CPauseScreenBackgroundMP1::DrawGameCaptureFrameBuffer(const CStateManager& mgr) const {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CStreamedGeometrySceneNodeMPTProxy& geometry = *logic.GetStreamedGeometry();
  geometry.BeginDrawRequest(kPrim_TriangleStrip, 4, kCM_None, SBlendModeState(kBM_Opaque),
                            SDepthModeState(kDM_Always), CTransform4f::skIdentity,
                            rstl::optional_object< CToken >());
  geometry.SetViewProjectionType(SStreamedGeometryDrawRequest::kVPT_Normalized);
  geometry.SetTextureWrapMode(kTW_Wrap);
  geometry.AddVertex(CVector3f(-1.f, 1.f, 0.f), skCorners[0], skWhite);
  geometry.AddVertex(CVector3f(-1.f, -1.f, 0.f), skCorners[1], skWhite);
  geometry.AddVertex(CVector3f(1.f, 1.f, 0.f), skCorners[2], skWhite);
  geometry.AddVertex(CVector3f(1.f, -1.f, 0.f), skCorners[3], skWhite);
  geometry.EndDrawRequest(*logic.RenderCommandState(), 2,
                          CStreamedGeometrySceneNodeMPTProxy::kUFBTO_Yes,
                          CStreamedGeometrySceneNodeMPTProxy::kUDTM_No);
}

float CPauseScreenBackgroundMP1::GetPauseFactor() const { return __builtin_fabsf(mBlurAmount); }
