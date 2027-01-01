#include "MetroidPrime/CAutoMapperMP1.hpp"

#include "GuiSys/CGuiMap.hpp"
#include "GuiSys/CGuiMapContextSceneNode.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidget.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Graphics/CModelFlagsMPT.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "MetroidPrime/CEulerAngles.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "MetroidPrime/CMapWorldInfoMP1.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CMappableObjectMP1.hpp"
#include "MetroidPrime/CMiniMapMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfoMP1.hpp"
#include "MetroidPrime/CUniverseMapMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/CWorldMapMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CGameCameraMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NRenderUtilMPT.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Player/CWorldStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakAutoMapperMP1.hpp"

extern "C" float fmodf(float, float);

using NGuiMapFormat::CMapRenderState;
using NMapUtilsMP1::CAutoPilotInstruction;
using NMapUtilsMP1::SDrawableBeacon;

namespace {
typedef rstl::reserved_vector< CMessageTableManager::STextParam, 5 > TTextParams;

const char* const kRotationIcons[] = {"LeftStick_Idle",     "LeftStick_Up",   "LeftStick_UpLeft",
                                      "LeftStick_Left",     "LeftStick_DownLeft", "LeftStick_Down",
                                      "LeftStick_DownRight", "LeftStick_Right", "LeftStick_UpRight"};
const char* const kZoomOutIcons[] = {"ZoomOut_Idle", "ZoomOut_Pressed"};
const char* const kZoomInIcons[] = {"ZoomIn_Idle", "ZoomIn_Pressed"};
const char* const kPanIcons[] = {"RightStick_Idle",     "RightStick_Up",   "RightStick_UpLeft",
                                 "RightStick_Left",     "RightStick_DownLeft", "RightStick_Down",
                                 "RightStick_DownRight", "RightStick_Right", "RightStick_UpRight"};

inline void add_text(TTextParams& params, const rstl::u16string& text) {
  CMessageTableManager::STextParam param;
  param.mText = text;
  params.push_back(param);
}

inline bool is_pressed(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                      CCommandFrame::kFM_Filtered);
}

inline void play_sound(const CObjectId& sound) {
  NMP1AudioUtils::CSfxManager::SfxStart(sound, 0x7f, 0x40, true, 0x7f, false, 0);
}

inline void set_text(CGuiTextPane* pane, const rstl::u16string& text) {
  pane->TextSupport().SetText(text, nullptr, false, CGuiTextSupport::kFR_No);
}

inline rstl::u16string joined(const rstl::u16string& a, const rstl::u16string& b) {
  rstl::u16string result(a);
  result.append(b);
  return result;
}

inline const char* legend_text(bool shown, const char* text) {
  return shown ? text : "[0552A456]_MapLegendText_NotVisible";
}

inline float to_float(uint bits) { return __builtin_bit_cast(float, bits); }
} // namespace

CAutoMapperMP1::CAutoMapperMP1(const CStateManager& mgr)
: mLoadPhase(kLP_LoadResources)
, mLoadedMapScreen(nullptr)
, mMiniMapSamus(gpResourceStore->GetObj("CMDL_MiniMapSamus"))
, mMapCompass(gpResourceStore->GetObj("CMDL_MapCompass"))
, mMapCompassShell(gpResourceStore->GetObj("CMDL_MapCompassShell"))
, mIcons(9, gpResourceStore->GetObj("TXTR_IconA"))
, mHintIcon(gpResourceStore->GetObj("TXTR_Hint"))
, mHintStringTable(0)
, mPanSound(CAudioHandle::NullHandle())
, mRotateSound(CAudioHandle::NullHandle())
, mZoomSound(CAudioHandle::NullHandle())
, mPulseTime(0.f)
, mPulse(0.f)
, mRotationIcon(kSI_Idle)
, mPanIcon(kSI_Idle)
, mZoomOutIcon(kBI_Idle)
, mZoomInIcon(kBI_Idle)
, mSwitchPressed(false)
, mAreaNamePane(nullptr)
, mHintPane(nullptr)
, mInstructionsPane(nullptr)
, mLegendPane(nullptr)
, mLeftPane(nullptr)
, mLeftPaneHidden(0.f)
, x3ac_(0)
, mLeaveState(kLS_Stay)
, mEnteringWorld(false)
, mMaps(3)
, mState(NGuiMapFormat::kS_MiniMap)
, mLastState(NGuiMapFormat::kS_MiniMap)
, mNodesBuilt(false)
, mFramesUntilVisible(0)
, mController(mgr) {
  mMiniMapSamus.Lock();
  mMapCompass.Lock();
  mMapCompassShell.Lock();
  for (int i = 0; i < mIcons.size(); ++i) {
    CToken icon = gpResourceStore->GetObj(
        CObjectTag('TXTR', CMappableObjectMP1::GetMapIcon(COsContext::GetLanguage(), CMappableObjectMP1::EMappableObjectIcon(i)),
                   CObjectId::Invalid(), nullptr));
    icon.Lock();
    mIcons[i] = icon;
  }
  mHintIcon.Lock();
  mMaps[NGuiMapFormat::kS_MiniMap] = rstl::make_ncrc_ptr< CMiniMapMP1 >();
  mMaps[NGuiMapFormat::kS_WorldMap] = rstl::make_ncrc_ptr< CWorldMapMP1 >();
  mMaps[NGuiMapFormat::kS_Universe] = rstl::make_ncrc_ptr< CUniverseMapMP1 >();
}

CAutoMapperMP1::~CAutoMapperMP1() {
  if (mLoadedMapScreen != nullptr) {
    mLoadedMapScreen->ReleaseSceneNodeProxies();
    mLoadedMapScreen = nullptr;
  }
  NMP1AudioUtils::CSfxManager::KillAll(NMP1AudioUtils::CSfxManager::kSC_PauseScreen);
}

float CAutoMapperMP1::GetTransitionLerp() const {
  if (mInterpolator.IsInterpolating() && mState != mLastState) {
    const float t = mInterpolator.GetLerpValue();
    return mState > mLastState ? t : 1.f - t;
  }
  return 1.f;
}

float CAutoMapperMP1::GetFrameAlpha() const {
  if (IsFullyInMapScreen()) {
    return 1.f;
  }
  const float t = mInterpolator.GetLerpValue();
  return mState != NGuiMapFormat::kS_MiniMap ? t : 1.f - t;
}

bool CAutoMapperMP1::IsFullyInMapScreen() const {
  return mState != NGuiMapFormat::kS_MiniMap && mLastState != NGuiMapFormat::kS_MiniMap;
}

bool CAutoMapperMP1::IsInOrTransitioningToMapScreenState() const { return mState != NGuiMapFormat::kS_MiniMap; }

void CAutoMapperMP1::Init(const CStateManager& mgr, const CGuiCamera& camera, CQuaternion orientation,
                          const CVector3f& position, const rstl::vector< CVector3f >& window) {
  CMiniMapMP1* miniMap = static_cast< CMiniMapMP1* >(mMaps[NGuiMapFormat::kS_MiniMap].get());
  miniMap->RenderState().x10_ = orientation;
  miniMap->RenderState().x20_ = position;
  miniMap->SetMapWindow(window);
  for (int i = 0; i < 3; ++i) {
    mMaps[i]->Init(mgr, mController, camera);
  }
}

bool CAutoMapperMP1::CheckLoadComplete() {
  switch (mLoadPhase) {
  case kLP_LoadResources:
    if (!mHintIcon.HasLoaded()) {
      return false;
    }
    for (const CToken& icon : mIcons) {
      if (!icon.HasLoaded()) {
        return false;
      }
    }
    if (!mMiniMapSamus.TryToCache() || !mMapCompass.TryToCache() || !mMapCompassShell.TryToCache()) {
      return false;
    }
    mLoadPhase = kLP_LoadUniverse;
    [[fallthrough]];
  case kLP_LoadUniverse:
    if (!mController.CheckLoadComplete()) {
      return false;
    }
    mLoadPhase = kLP_Done;
    [[fallthrough]];
  case kLP_Done:
    return true;
  default:
    return false;
  }
}

void CAutoMapperMP1::Touch(IObjectStore& store, const CObjectId& area, CStateManager& mgr) {
  if (!mNodesBuilt) {
    const rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->GetMasterScene();
    rstl::vector< rstl::rc_ptr< ISceneNodeHandle > > samus;
    samus.reserve(1);
    rstl::vector< rstl::rc_ptr< ISceneNodeHandle > > compass;
    compass.reserve(2);
    if (mSamusNode.get() == nullptr) {
      const CGuiModelCreateData data(CRenderSceneNodeCreateData("CAutoMapperMP1-MiniMapSamus"), &store,
                                     gpResourceStore->GetObj("CMDL_MiniMapSamus").GetObjectTag().GetId(), area);
      mSamusNode.reset(CGuiModelSceneNodeProxy::Build(scene, data, CTransform4f::skIdentity, true));
      mSamusNode->Set92(10);
      mSamusNode->SetActive(true);
      samus.push_back(mSamusNode->GetNode());
    }
    if (mCompassShellNode.get() == nullptr) {
      const CGuiModelCreateData data(CRenderSceneNodeCreateData("CAutoMapperMP1-MapCompassShell"), &store,
                                     gpResourceStore->GetObj("CMDL_MapCompassShell").GetObjectTag().GetId(), area);
      mCompassShellNode.reset(CGuiModelSceneNodeProxy::Build(scene, data, CTransform4f::skIdentity, true));
      mCompassShellNode->Set92(10);
      mCompassShellNode->SetActive(true);
      compass.push_back(mCompassShellNode->GetNode());
    }
    if (mCompassNode.get() == nullptr) {
      const CGuiModelCreateData data(CRenderSceneNodeCreateData("CAutoMapperMP1-MapCompass"), &store,
                                     gpResourceStore->GetObj("CMDL_MapCompass").GetObjectTag().GetId(), area);
      mCompassNode.reset(CGuiModelSceneNodeProxy::Build(scene, data, CTransform4f::skIdentity, true));
      mCompassNode->Set92(10);
      mCompassNode->SetActive(true);
      compass.push_back(mCompassNode->GetNode());
    }
    if (mMapNode.get() == nullptr) {
      InitMapSceneNodeProxy(scene, store, samus, compass);
    }
    mNodesBuilt = mSamusNode.get() != nullptr && mCompassNode.get() != nullptr &&
                  mCompassShellNode.get() != nullptr && mMapNode.get() != nullptr;
  }
  mController.SetCurrPlayerWorld(GameLogicMP1(mgr).GetWorld());
}

void CAutoMapperMP1::InitMapSceneNodeProxy(const rstl::ncrc_ptr< CSceneProxy >& scene, IObjectStore& store,
                                           const rstl::vector< rstl::rc_ptr< ISceneNodeHandle > >& samus,
                                           const rstl::vector< rstl::rc_ptr< ISceneNodeHandle > >& compass) {
  if (mMapNode.get() != nullptr) {
    return;
  }
  const CObjectId icons[] = {
      mIcons[2].GetObjectTag().GetId(), mIcons[0].GetObjectTag().GetId(), mIcons[1].GetObjectTag().GetId(),
      mIcons[3].GetObjectTag().GetId(), mIcons[4].GetObjectTag().GetId(), mIcons[5].GetObjectTag().GetId(),
      mIcons[6].GetObjectTag().GetId(), mIcons[7].GetObjectTag().GetId(), mIcons[8].GetObjectTag().GetId(),
      mHintIcon.GetObjectTag().GetId()};
  {
    const CGuiMapContextSceneNodeCreateData createData(
        "GuiMapContextNode", &store, CGuiMapContextSceneNodeCreateData::TIcons(icons, icons + 10), "TXTR_MiniMap",
        gpTweakAutoMapper->x428_, gpTweakAutoMapper->x418_, CVector3f(75.f, 20.f, 75.f));
    mMapNode.reset(CGuiMapContextSceneNodeProxy::Build(scene, true, 19, createData));
  }
  mMapNode->SetActive(true);
  SGuiMapRenderData& data = mMapNode->Data();
  data.x10_ = CVector2f(0.f, 0.0006103497f);
  data.xf8_ = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mDoorColors[0]);
  data.x118_ = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mAreaFlashPulseColor);
  data.x128_[0] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mSurfColorUnvisited);
  data.x128_[1] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mSurfColorVisited);
  data.x128_[2] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mSurfaceSelectColorUnvisited);
  data.x128_[3] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mSurfaceSelectColorVisited);
  data.x16c_[0] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mOutlineColorUnvisited);
  data.x16c_[1] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mOutlineColorVisited);
  data.x16c_[2] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mOutlineSelectColorUnvisited);
  data.x16c_[3] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->mOutlineSelectColorVisited);
  data.x1b0_[0] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x2f8_);
  data.x1b0_[1] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x2d8_);
  data.x1b0_[2] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x338_);
  data.x1b0_[3] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x318_);
  data.x1f4_[0] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x308_);
  data.x1f4_[1] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x2e8_);
  data.x1f4_[2] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x348_);
  data.x1f4_[3] = CGraphicsMath::Linear_To_SRGB(gpTweakAutoMapper->x328_);
  data.x2d8_ = samus;
  data.x2e8_ = compass;
  mController.InitializeUniverseRenderData(mMapNode->Data());
}

void CAutoMapperMP1::UpdatePulseTime(float dt) {
  if (IsFullyInMapScreen()) {
    mPulseTime = fmodf(mPulseTime + dt, 0.75f);
    const float time = mPulseTime;
    mPulse = (time < 0.375f ? time : 0.75f - time) / 0.375f;
  }
}

void CAutoMapperMP1::UpdateMapScreen(const CStateManager& mgr, float dt) {
  if (mMapScreen.get() != nullptr && mLoadedMapScreen == nullptr && mMapScreen->TryToCache()) {
    mLoadedMapScreen = mMapScreen->GetLast();
    mHintPane = static_cast< CGuiTextPane* >(mLoadedMapScreen->FindWidget("textpane_hint"));
    mInstructionsPane = static_cast< CGuiTextPane* >(mLoadedMapScreen->FindWidget("textpane_instructions"));
    mInstructionsPane->TextSupport().SetTextByStringId("Blank", false, CGuiTextSupport::kFR_No);
    mInstructionsPane->TextSupport().SetShouldRenderDuringRebuild(true);
    mLegendPane = static_cast< CGuiTextPane* >(mLoadedMapScreen->FindWidget("textpane_maplegend"));
    mLegendPane->TextSupport().SetIsWrap(false);
    mLegendPane->TextSupport().SetIsAdjustLineToImageHeight(true);
    {
      const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
      TTextParams params;
      add_text(params, CStringTableMPT::GetString(legend_text(logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_WaveBeam),
                                                              "[0552A456]_MapLegendText_PurpleDoorText")));
      add_text(params, CStringTableMPT::GetString(legend_text(logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_IceBeam),
                                                              "[0552A456]_MapLegendText_WhiteDoorText")));
      add_text(params, CStringTableMPT::GetString(legend_text(logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_PlasmaBeam),
                                                              "[0552A456]_MapLegendText_RedDoorText")));
      add_text(params, CStringTableMPT::GetString(
                           legend_text(!gpGameState->IsIntroLevel() &&
                                           logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_Missiles),
                                       "[0552A456]_MapLegendText_GreyDoorText")));
      rstl::u16string text;
      CStringTableMPT::GetString("MapLegend", params, text);
      set_text(mLegendPane, text);
    }
    mLeftPane = mLoadedMapScreen->FindWidget("basewidget_leftpane");
    mAreaNamePane = static_cast< CGuiTextPane* >(mLoadedMapScreen->FindWidget("textpane_areaname"));
    mAreaNamePane->SetIsAlwaysDepthRead(false);
  }
  if (mLoadedMapScreen != nullptr) {
    mLoadedMapScreen->Touch(*gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
                            mgr.SceneManager()->GetMasterScene(),
                            NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
    mLoadedMapScreen->Update(dt);
  }
  switch (gpGameState->GetSystemState().GetAutoMapperPaneMode()) {
  case CSystemStateMP1::kAMPM_Both:
    mLeftPaneHidden -= dt * 2.f;
    break;
  case CSystemStateMP1::kAMPM_OnlyInstructions:
  case CSystemStateMP1::kAMPM_None:
    mLeftPaneHidden += dt * 2.f;
    break;
  }
  mLeftPaneHidden = CMath::NeonMax(CMath::NeonMin(mLeftPaneHidden, 1.f), 0.f);
  if (mLeftPane != nullptr) {
    mLeftPane->SetO2PTransform(CTransform4f::Translate(CVector3f(-18.f, 0.f, -0.f) * mLeftPaneHidden) *
                               mLeftPane->GetIdleXform());
  }
}

void CAutoMapperMP1::UpdateMapAlphaValues(const CStateManager& mgr, float alpha, CMapRenderState& state) {
  const float hudAlpha = gpGameState->GetGameOptions().GetHudAlphaF();
  state.mMapAlpha = 1.f;
  state.mUniverseAlpha = 0.f;
  if (mInterpolator.IsInterpolating()) {
    const float t = mInterpolator.GetLerpValue();
    const float rest = 1.f - t;
    if (mState == NGuiMapFormat::kS_MiniMap) {
      state.mMapAlpha = rest + hudAlpha * alpha * t;
    } else if (mLastState == NGuiMapFormat::kS_MiniMap) {
      state.mMapAlpha = t + hudAlpha * alpha * rest;
    }
    if (mState == NGuiMapFormat::kS_Universe) {
      state.mUniverseAlpha = t;
    } else if (mLastState == NGuiMapFormat::kS_Universe) {
      state.mUniverseAlpha = rest;
    }
  } else if (IsInState(NGuiMapFormat::kS_Universe)) {
    state.mUniverseAlpha = 1.f;
  } else if (IsInState(NGuiMapFormat::kS_MiniMap)) {
    state.mMapAlpha = hudAlpha * alpha;
  }
  state.mSamusAlpha = state.mMapAlpha;
  state.mBeaconAlpha = 0.f;
  if (!IsFullyInMapScreen() || !(state.mUniverseAlpha < 1.f)) {
    return;
  }
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const IWorldMP1* const world = mController.GetFocusWorld();
  const float scale = gpTweakAutoMapper->x454_;
  const CAutoPilotInstruction& instruction = *mInstructions.begin();
  float beaconAlpha = 0.f;
  if (instruction.GetInstruction() == NMapUtilsMP1::kI_ShowBeacon) {
    const float time = to_float(instruction.GetParam());
    float pulse = -1.f;
    bool found = false;
    if (mController.GetSelectedAreaAssetId() == logic.GetCurrentAreaAssetId() &&
        world->IGetWorldAssetId() == logic.GetWorld()->IGetWorldAssetId()) {
      pulse = time * 8.f;
      found = true;
    } else {
      for (const SDrawableBeacon& beacon : mBeacons) {
        if (beacon.mWorldAssetId == world->IGetWorldAssetId() &&
            beacon.mAreaAssetId == mController.GetSelectedAreaAssetId()) {
          pulse = (1.f - CMath::NeonMax((time - 0.5f) * 2.f, 0.f)) * 4.f;
          found = true;
          break;
        }
      }
    }
    if (found) {
      const float phase = fmodf(pulse, 1.f);
      beaconAlpha = scale * (phase < 0.5f ? phase : 1.f - phase) * 2.f;
    }
  }
  state.mBeaconAlpha = beaconAlpha;
}

const CObjectId& CAutoMapperMP1::GetSelectedAreaAssetId() const { return mController.GetSelectedAreaAssetId(); }

void CAutoMapperMP1::UpdateMapRenderData(const CStateManager& mgr, CMapRenderState& state, bool visible) {
  if (mMapNode.get() == nullptr) {
    return;
  }
  if (mController.CheckAndConsumeWorldChangedFlag()) {
    bool clear = true;
    if (mController.GetFocusWorld() != nullptr) {
      const CObjectId& current = gpGameState->GetCurrentWorldId();
      const int index = mController.GetFocusWorldIndex();
      IWorldMP1* world = current == mController.GetFocusWorld()->IGetWorldAssetId() ? mController.PlayerWorld()
                                                                                  : mController.DummyWorld(index);
      clear = false;
      if (world->IHasMapWorld()) {
        CMapWorldMP1* mapWorld = world->IMapWorld();
        CGuiMap* map = world->IGetGuiMapPtr();
        if (map != nullptr && mapWorld->GetAreas().size() > 0) {
          map->CopyRenderResourceData(mMapNode->Data().mResourceData);
          mapWorld->CopyMappableObjectData(mMapNode->Data().mObjectData);
          mMapNode->ResetAreaCount(mapWorld->GetAreas().size());
          mMapNode->Data().mChanged |= SGuiMapRenderData::kC_World;
        } else {
          clear = true;
        }
      }
    }
    if (clear) {
      mMapNode->Data().mResourceData.reset();
      mMapNode->Data().mObjectData.reset();
      mMapNode->ResetAreaCount(0);
    }
  }
  if (mMapNode->IsVisible() != visible) {
    if (visible) {
      if (mFramesUntilVisible == 0) {
        mFramesUntilVisible = 3;
      } else if (--mFramesUntilVisible == 0) {
        mMapNode->SetVisible(true);
      }
    } else {
      mFramesUntilVisible = 0;
      mMapNode->SetVisible(false);
    }
  }
  SGuiMapRenderData& data = mMapNode->Data();
  UpdateMapRefreshData(mgr, data);
  data.mState = mState;
  data.mTransitionLerp = GetTransitionLerp();
  data.mInterpolating = mInterpolator.IsInterpolating();
  data.mViewport = state.mViewport;
  data.mWorldOffset = mController.GetUniverseOffsetForWorld(mController.GetFocusWorldIndex());
  data.x24_ = state.x3c_;
  data.x34_ = state.x4c_;
  data.x44_ = int(__builtin_floorf(state.x34_ + 0.5f));
  data.mCameraOrientation = state.mCameraOrientation;
  data.mAreaPoint = state.mAreaPoint;
  data.mCameraAngle = state.mCameraAngle;
  data.mCameraDistance = state.mCameraDistance;
  data.mDrawDepth2 = state.mDrawDepth2;
  const int width = gpGameGraphics->GetContextWidth();
  data.mScreenSize = CVector2i(width, gpGameGraphics->GetContextHeight());
  data.mPlayerAreaIndex = state.mPlayerAreaIndex;
  data.mSelectedAreaIndex = state.xb8_[0];
  data.x300_[0] = state.xb8_[1];
  data.x300_[1] = state.xb8_[2];
  data.x300_[2] = state.xb8_[3];
  data.x300_[3] = state.xb8_[4];
  data.mDrawDepth1 = state.mDrawDepth1;
  data.mPulse = IsFullyInMapScreen() ? mPulse : 0.f;
  data.mBeaconPulse = IsFullyInMapScreen() ? state.mBeaconAlpha : 0.f;
  data.mAlphaSurfaceVisited = state.mAlphaSurfaceVisited;
  data.mAlphaOutlineVisited = state.mAlphaOutlineVisited;
  data.mAlphaSurfaceUnvisited = state.mAlphaSurfaceUnvisited;
  data.mAlphaOutlineUnvisited = state.mAlphaOutlineUnvisited;
  data.xcc_ = state.mSamusAlpha;
  data.xd0_ = state.mUniverseAlpha;
  data.xd8_ = CColor4f(1.f, 1.f, 1.f, state.x38_);
  data.xe8_ = gpTweakAutoMapper->x184_;
  const CColor4f* color;
  switch (gpGameState->GetGameOptions().GetColorAssistMode()) {
  case CTrilogyUtilMPT::kCAM_Mode1:
  case CTrilogyUtilMPT::kCAM_Mode2:
    color = &gpTweakAutoMapper->x2b8_;
    break;
  case CTrilogyUtilMPT::kCAM_Mode3:
    color = &gpTweakAutoMapper->x2c8_;
    break;
  default:
    color = &gpTweakAutoMapper->mOpenDoorColor;
    break;
  }
  data.x108_ = CGraphicsMath::Linear_To_SRGB(*color);
  data.xd4_ = gpTweakAutoMapper->x450_;
  mController.UpdateMapVisibility(mgr, *mMapNode,
                                  mState == NGuiMapFormat::kS_MiniMap &&
                                      (!data.mInterpolating || data.mTransitionLerp <= 0.19999999f));
  const IWorldMP1* const world = mController.GetFocusWorld();
  if (world != nullptr && world->IHasMapWorld()) {
    const CMapWorldMP1* const mapWorld = world->IGetMapWorld();
    for (const SDrawableBeacon& beacon : mBeacons) {
      if (beacon.mWorldAssetId == world->IGetWorldAssetId()) {
        const CMapAreaMP1* const area = mapWorld->GetMapArea(beacon.mAreaAssetId).get();
        if (area != nullptr && beacon.mType == NMapUtilsMP1::kB_Other) {
          const float alpha = beacon.mAlpha * (IsFullyInMapScreen() ? 1.f : state.mAlphaSurfaceVisited);
          AddMapHint(area->GetAreaIndex(), area->GetBoundingBox().GetCenterPoint(), alpha);
        }
      }
    }
  }
}

void CAutoMapperMP1::UpdateMapRefreshData(const CStateManager& mgr, SGuiMapRenderData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const float health = CMath::NeonMax(CMath::CeilingF(logic.GetPlayerState()->GetHealthInfo().GetHP()), 0.f);
  const int tanks = logic.GetPlayerState()->GetItemCapacity(CPlayerStateMP1::kIT_EnergyTanks);
  const int maxTanks = int(gpTweakAutoMapper->x1b0_);
  const float tankHealth = CPlayerStateMP1::GetEnergyTankCapacity() * float(tanks < maxTanks ? tanks : maxTanks);
  const float maxHealth = CPlayerStateMP1::GetBaseHealthCapacity() + tankHealth;
  float lost = 0.f;
  float low = 0.f;
  if (health < maxHealth) {
    const float rest = health / maxHealth;
    lost = 1.f - rest;
    if (rest < gpTweakAutoMapper->x1b8_) {
      low = 1.f - rest / gpTweakAutoMapper->x1b8_;
    }
  }
  data.mLostHealth = lost;
  data.mLowHealth = low;
  data.x98_ = gpTweakAutoMapper->x19c_;
  data.x9c_ = gpTweakAutoMapper->x1a0_;
  data.xa0_ = gpTweakAutoMapper->x1a4_;
  data.xa4_ = gpTweakAutoMapper->x1a8_;
  data.xa8_ = gpTweakAutoMapper->x1ac_;
  data.xac_ = gpTweakAutoMapper->x1b4_;
  data.x8c_ = gpTweakAutoMapper->x194_;
  data.mRefreshTime = fmodf(NRenderUtilMPT::GetSecondsMod900(), gpTweakAutoMapper->x198_) / gpTweakAutoMapper->x198_;
}

void CAutoMapperMP1::AddMapHint(int area, const CVector3f& position, float alpha) {
  if (mMapNode.get() != nullptr) {
    mMapNode->AddHint(area, position, alpha);
  }
}

void CAutoMapperMP1::UpdateSamusIcon(const CStateManager& mgr, const CStateManagerGameLogicMP1& logic) {
  if (mSamusNode.get() == nullptr) {
    return;
  }
  const IWorldMP1* const world = mController.GetFocusWorld();
  if (IsInState(NGuiMapFormat::kS_Universe) || world != logic.GetWorld()) {
    mSamusNode->SetActive(false);
    return;
  }
  float alpha = mRenderState.mSamusAlpha;
  float zoom;
  if (IsFullyInMapScreen()) {
    zoom = (mRenderState.mCameraDistance - gpTweakAutoMapper->mMinCamDist) /
           (gpTweakAutoMapper->mMaxCamDist - gpTweakAutoMapper->mMinCamDist) * 3.f;
  } else {
    zoom = mRenderState.mCameraDistance / NMapUtilsMP1::get_min_camera_distance(NGuiMapFormat::kS_MiniMap);
    alpha *= mRenderState.mAlphaSurfaceVisited;
  }
  const float size = CMath::Clamp(1.f, zoom + 1.f, 4.f);
  const float pulse = (CMath::FastSinR(NRenderUtilMPT::GetSecondsMod900() * 5.f + -1.5707964f) + 1.f) * 0.5f;
  const float scale = size * (CMath::Clamp(0.f, pulse, 1.f) * 0.25f + 1.f);
  CColor4f color = gpTweakAutoMapper->mMiniMapSamusModColor;
  color.SetAlpha(alpha * color.GetAlpha());
  CVector3f areaOffset(0.f, 0.f, 0.f);
  if (world->IHasMapWorld()) {
    const CMapAreaMP1* const area = world->IGetMapWorld()->GetMapArea(mController.GetPlayerAreaAssetId()).get();
    areaOffset = area != nullptr ? area->GetX60() : CVector3f::skZeroVector;
  }
  const CGameCameraMP1& camera = logic.GetCameraManager()->GetCurrentCamera(mgr);
  const CVector3f position = logic.GetPlayer()->GetTransform().GetTranslation();
  const CTransform4f xf =
      CTransform4f::Translate(areaOffset + position +
                              mController.GetUniverseOffsetForWorld(mController.GetFocusWorldIndex())) *
      CTransform4f::RotateY(CRelAngle::FromRadians(camera.GetYaw()));
  const CTransform4f scaleXf = CTransform4f::Scale(scale);
  const CTransform4f iconXf = xf * CTransform4f::Translate(CVector3f(0.f, scale * 3.f, 0.f)) * scaleXf;
  const CModelFlagsMPT flags = CModelFlagsMPT::AlphaBlended(color).DepthCompareUpdate(false, true);
  mSamusNode->SetTransform(iconXf);
  mSamusNode->SetModelFlags(flags);
  mSamusNode->SetActive(true);
}

void CAutoMapperMP1::UpdateCompass() {
  if (mCompassNode.get() == nullptr || mCompassShellNode.get() == nullptr) {
    return;
  }
  const CTransform4f scale = CTransform4f::Scale(0.8f);
  const CTransform4f place = CTransform4f::Translate(CVector3f(-6.4f, 2.25f, 0.f));
  const CEulerAngles angles = CEulerAngles::FromQuaternion(mRenderState.mCameraOrientation, CEulerAngles::kN_Yes);
  CTransform4f rotation = CTransform4f::RotateX(angles.GetPitch());
  const CTransform4f shellXf = place * rotation * scale;
  rotation = rotation * CTransform4f::RotateY(angles.GetYaw());
  const CTransform4f compassXf = place * rotation * scale;
  const CModelFlagsMPT flags =
      CModelFlagsMPT::Additive(GetFrameAlpha() * 0.5f).DepthCompareUpdate(false, false).CullModeOff();
  mCompassShellNode->SetTransform(shellXf);
  mCompassShellNode->SetModelFlags(flags);
  mCompassNode->SetTransform(compassXf);
  mCompassNode->SetModelFlags(flags);
}

void CAutoMapperMP1::Update(float dt, const CStateManager& mgr, const CGuiCamera& camera, float alpha, bool visible) {
  mController.Update(mgr);
  UpdatePulseTime(dt);
  UpdateMapScreen(mgr, dt);
  const bool changing = mState != mLastState;
  Map().Update(mgr, mController, camera, dt, changing, mRenderState);
  if (mInterpolator.IsInterpolating()) {
    IMapMP1& map = Map();
    const NGuiMapFormat::EState last = mMaps[mLastState]->GetState();
    const float t = mInterpolator.Update(dt);
    map.TransitionFrom(camera, last, mLastRenderState, t, mRenderState);
    if (!mInterpolator.IsInterpolating() && mLeaveState == kLS_Collapse) {
      mLeaveState = kLS_Leave;
    }
  } else if (changing) {
    CompleteMapperStateTransition(mgr);
  }
  UpdateMapAlphaValues(mgr, alpha, mRenderState);
  UpdateMapRenderData(mgr, mRenderState, visible);

  const char* name = mAreaName.data();
  if (IsInState(NGuiMapFormat::kS_Universe)) {
    const IWorldMP1* world = mController.DummyWorld(mController.GetFocusWorldIndex());
    if (world == nullptr || !const_cast< IWorldMP1* >(world)->ICheckWorldComplete(mgr)) {
      world = mController.GetFocusWorld();
    }
    if (world != nullptr) {
      name = world->IGetStringTableEntry().data();
    }
  } else if (mController.HasValidWorld()) {
    const rstl::ncrc_ptr< CMapAreaMP1 > area = mController.GetSelectedMapArea();
    CGameStateMP1* const state = gpGameState;
    const char* areaName = "";
    if (area.get() != nullptr) {
      const CObjectId& id = mController.GetSelectedAreaAssetId();
      const CMapWorldInfoMP1* const info =
          state->StateForWorld(mController.GetFocusWorld()->IGetWorldAssetId()).GetMapWorldInfo().get();
      if (info->IsAreaRhsVisible(id) || info->IsAreaVisited(id)) {
        areaName = area->GetName().data();
      }
    }
    name = areaName;
  }
  if (mAreaName.compare(name) != 0) {
    mAreaName = name;
  }
  if (mAreaNamePane != nullptr) {
    if (CMessageTableManager::Instance()->StringExists(mAreaName.data())) {
      mAreaNamePane->TextSupport().SetTextByStringId(mAreaName.data(), false, CGuiTextSupport::kFR_No);
    } else {
      set_text(mAreaNamePane, rstl::u16string_l(u""));
    }
  }
  if (IsInState(NGuiMapFormat::kS_WorldMap)) {
    const uint table =
        NMapUtilsMP1::get_hint_beacon_string_table_id(mController.GetSelectedAreaAssetId(), mBeacons);
    if (table != mHintStringTable) {
      mHintStringTable = table;
      if (table != 0) {
        mHintStrings.assign(CStringTableMPT(table));
      } else {
        mHintStrings.clear();
      }
    }
  }
  mController.UpdateDummyWorldLoading(mgr);
  UpdateSamusIcon(mgr, GameLogicMP1(mgr));
  UpdateCompass();
}

void CAutoMapperMP1::LeaveMapScreen(const CStateManager&) { mLeaveState = kLS_Leave; }

void CAutoMapperMP1::CompleteMapperStateTransition(const CStateManager& mgr) {
  switch (mState) {
  case NGuiMapFormat::kS_MiniMap:
    if (mLoadedMapScreen != nullptr) {
      mLoadedMapScreen->ReleaseSceneNodeProxies();
      mLoadedMapScreen = nullptr;
    }
    mMapScreen.reset();
    mAreaNamePane = nullptr;
    mHintPane = nullptr;
    mInstructionsPane = nullptr;
    mLegendPane = nullptr;
    mLeftPane = nullptr;
    break;
  case NGuiMapFormat::kS_WorldMap:
    mController.RecalculateWorldSphere(mgr);
    mPulseTime = 0.f;
    mPulse = 0.f;
    break;
  case NGuiMapFormat::kS_Universe:
    if (mLeaveState == kLS_ShowUniverse) {
      CollapseMapToLeaveMapScreen(mgr);
    }
    break;
  }
  mLastState = mState;
}

void CAutoMapperMP1::Draw(const CStateManager& mgr) const {
  if (mLoadedMapScreen != nullptr) {
    CGuiRenderCommandState* state = GameLogicMP1(mgr).GuiRenderCommandState();
    mLoadedMapScreen->Draw(*state, 0.f, 0.f, CGuiWidgetDrawParms(GetFrameAlpha(), CVector3f::skZeroVector, false));
  }
}

void CAutoMapperMP1::ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input) {
  if (!mInterpolator.IsInterpolating() && IsInPlayerControlState()) {
    if (mEnteringWorld) {
      TryEnterMapWorld(mgr);
    } else if (!mInstructions.empty()) {
      ProcessAutoPilotInstructions(input.GetDeltaTime(), mgr);
    } else if (mLeaveState == kLS_Stay) {
      ProcessPlayerControllerInput(mgr, input);
    }
  }
  if (mInterpolator.IsInterpolating()) {
    if (IsInState(NGuiMapFormat::kS_Universe)) {
      mController.UpdateSelectedUniverseData(mgr, mRenderState);
      const int area = mRenderState.xb8_[4];
      Map().RenderState().xb8_[4] = area;
      const int world = mRenderState.xb8_[3];
      Map().RenderState().xb8_[3] = world;
    } else if (IsInState(NGuiMapFormat::kS_WorldMap)) {
      mController.UpdateSelectedWorldData(mgr, mRenderState);
      const int area = mRenderState.xb8_[0];
      Map().RenderState().xb8_[0] = area;
    }
  }
  if (IsInState(NGuiMapFormat::kS_Universe)) {
    mController.UpdateByAutoPilotInstructions(mInstructions);
  }
  if (mInstructionsPane != nullptr) {
    if (gpGameState->GetSystemState().GetAutoMapperPaneMode() == CSystemStateMP1::kAMPM_None) {
      set_text(mInstructionsPane, CStringTableMPT::GetString("[0552A456]_InstructionsMid"));
    } else {
      TTextParams params;
      add_text(params, CStringTableMPT::GetString(kRotationIcons[mRotationIcon]));
      add_text(params, CStringTableMPT::GetString(kZoomOutIcons[mZoomOutIcon]));
      add_text(params, CStringTableMPT::GetString(kZoomInIcons[mZoomInIcon]));
      add_text(params, CStringTableMPT::GetString(kPanIcons[mPanIcon]));
      rstl::u16string text;
      CStringTableMPT::GetString("MapInstructions", params, text);
      if ((mLastState == NGuiMapFormat::kS_WorldMap && mController.CanEnter()) ||
          mLastState == NGuiMapFormat::kS_Universe) {
        TTextParams swapParams;
        add_text(swapParams, CStringTableMPT::GetString(mLastState == NGuiMapFormat::kS_Universe
                                                            ? "[0552A456]_InstructionsRightUniverse"
                                                            : "[0552A456]_InstructionsRightWorld"));
        rstl::u16string swapText;
        CStringTableMPT::GetString("MapSwapInstructions", swapParams, swapText);
        text += swapText;
      }
      CGuiTextPane* const pane = mInstructionsPane;
      const rstl::u16string& exit = CStringTableMPT::GetString("MapExit");
      set_text(pane, joined(joined(exit, CStringTableMPT::GetString("[0552A456]_InstructionsMid")), text));
    }
  }
  if (mHintPane != nullptr) {
    if (mHintStrings.valid()) {
      mHintPane->SetIsVisible(true);
      CGuiTextPane* const pane = mHintPane;
      set_text(pane, mHintStrings->GetString(0));
    } else {
      mHintPane->SetIsVisible(false);
    }
  }
  if (is_pressed(mgr, input, NControlCommands::kC_ShowControls)) {
    CSystemStateMP1& system = gpGameState->SystemState();
    switch (system.GetAutoMapperPaneMode()) {
    case CSystemStateMP1::kAMPM_Both:
      system.SetAutoMapperPaneMode(CSystemStateMP1::kAMPM_OnlyInstructions);
      play_sound(NMP1AudioSounds::SFXui_x_legoff_00_oneshot);
      break;
    case CSystemStateMP1::kAMPM_OnlyInstructions:
      system.SetAutoMapperPaneMode(CSystemStateMP1::kAMPM_None);
      play_sound(NMP1AudioSounds::SFXui_x_legoff_01_oneshot);
      break;
    case CSystemStateMP1::kAMPM_None:
      system.SetAutoMapperPaneMode(CSystemStateMP1::kAMPM_Both);
      play_sound(NMP1AudioSounds::SFXui_x_legon_00_oneshot);
      break;
    }
  }
  if (mLeaveState == kLS_Stay && (is_pressed(mgr, input, NControlCommands::kC_MapLeave) ||
                                  is_pressed(mgr, input, NControlCommands::kC_MapExit))) {
    if (CanLeaveMapScreenImmediately(mgr)) {
      CollapseMapToLeaveMapScreen(mgr);
    } else if (mInstructions.empty()) {
      BeginMapperStateTransition(NGuiMapFormat::kS_Universe, mgr);
      mLeaveState = kLS_ShowUniverse;
    }
  }
}

bool CAutoMapperMP1::IsInPlayerControlState() const {
  return IsInState(NGuiMapFormat::kS_Universe) || IsInState(NGuiMapFormat::kS_WorldMap);
}

bool CAutoMapperMP1::TryEnterMapWorld(const CStateManager& mgr) {
  IWorldMP1* const world = mController.DummyWorld(mController.GetFocusWorldIndex());
  bool result = false;
  if (world != nullptr) {
    result = true;
    if (!world->ICheckWorldComplete(mgr) || !world->IHasMapWorld()) {
      return result;
    }
    mController.SetFocusWorld(world, false);
    mController.SetSelectedAreaAssetId(CObjectId::Invalid());
    mController.SetSelectionMode(mInstructions.empty() ? 4 : 5);
    mController.UpdateSelectedWorldData(mgr, Map().RenderState());
    BeginMapperStateTransition(NGuiMapFormat::kS_WorldMap, mgr);
  }
  mEnteringWorld = false;
  return result;
}

void CAutoMapperMP1::ProcessAutoPilotInstructions(float dt, const CStateManager& mgr) {
  mController.SetSelectionMode(5);
  CAutoPilotInstruction& instruction = *mInstructions.begin();
  float time = to_float(instruction.GetParam());
  const bool inspected = instruction.GetHasBeenInspected();
  instruction.SetHasBeenInspected(true);
  switch (instruction.GetInstruction()) {
  case NMapUtilsMP1::kI_PanToArea: {
    const uint hint = instruction.GetParam();
    const uint beacon = instruction.GetParam2();
    const CObjectId area =
        gpUniverseInfo->GetRedundantHintSet().GetHints()[int(hint)].GetBeacons()[int(beacon)].GetAreaAssetId();
    if (mController.GetFocusWorld()->IGetMapWorld()->GetMapArea(area).get() == nullptr) {
      return;
    }
    mLastRenderState = Map().RenderState();
    CMapRenderState& state = Map().RenderState();
    state.mAreaPoint = NMapUtilsMP1::get_area_point_of_interest(mController.GetFocusWorld(), area) +
                       mController.GetUniverseOffsetForWorld(mController.GetFocusWorldIndex());
    state.ClearInterpolationTypes();
    state.mPointInterpolation = CMapRenderState::kI_Linear;
    mInterpolator.Start(gpTweakAutoMapper->mHintPanTime * 2.f);
    break;
  }
  case NMapUtilsMP1::kI_PanToWorld: {
    const uint hint = instruction.GetParam();
    const uint beacon = instruction.GetParam2();
    const CObjectId world =
        gpUniverseInfo->GetRedundantHintSet().GetHints()[int(hint)].GetBeacons()[int(beacon)].GetWorldAssetId();
    const CVector3f center = mController.GetWorldCenter(world);
    mLastRenderState = Map().RenderState();
    CMapRenderState& state = Map().RenderState();
    state.mAreaPoint = center;
    state.ClearInterpolationTypes();
    state.mPointInterpolation = CMapRenderState::kI_Linear;
    mInterpolator.Start(gpTweakAutoMapper->mHintPanTime * 2.f);
    break;
  }
  case NMapUtilsMP1::kI_SwitchToUniverse:
    if (!mController.CanEnter()) {
      mInstructions.clear();
      return;
    }
    BeginMapperStateTransition(NGuiMapFormat::kS_Universe, mgr);
    break;
  case NMapUtilsMP1::kI_SwitchToWorld:
    mInstructions.erase(mInstructions.begin());
    mEnteringWorld = true;
    if (!TryEnterMapWorld(mgr)) {
      mInstructions.clear();
    }
    return;
  case NMapUtilsMP1::kI_ShowBeacon: {
    if (!inspected) {
      play_sound(instruction.GetParam2() != 0 ? NMP1AudioSounds::SFXui_x_hint_01_oneshot
                                              : NMP1AudioSounds::SFXui_x_hint_00_oneshot);
    }
    time = CMath::NeonMax(time - dt, 0.f);
    instruction.SetParam(__builtin_bit_cast(uint, time), 0);
    const IWorldMP1* const world = mController.GetFocusWorld();
    const CObjectId& worldId = world != nullptr ? world->IGetWorldAssetId() : CObjectId::Invalid();
    for (SDrawableBeacon& beacon : mBeacons) {
      if (beacon.mWorldAssetId == worldId && beacon.mAreaAssetId == mController.GetSelectedAreaAssetId()) {
        beacon.mType = NMapUtilsMP1::kB_Other;
        beacon.mAlpha = 1.f - CMath::NeonMin(time * 2.f, 1.f);
        break;
      }
    }
    if (time != 0.f) {
      return;
    }
    break;
  }
  case NMapUtilsMP1::kI_ZoomIn: {
    mLastRenderState = Map().RenderState();
    CMapRenderState& state = Map().RenderState();
    state.mCameraDistance = gpTweakAutoMapper->mCamDist;
    state.ClearInterpolationTypes();
    state.mCameraInterpolation = CMapRenderState::kI_Linear;
    mInterpolator.Start(0.5f);
    break;
  }
  case NMapUtilsMP1::kI_ZoomOut: {
    mLastRenderState = Map().RenderState();
    CMapRenderState& state = Map().RenderState();
    state.mCameraDistance = gpTweakAutoMapper->mMaxCamDist;
    state.ClearInterpolationTypes();
    state.mCameraInterpolation = CMapRenderState::kI_Linear;
    mInterpolator.Start(0.5f);
    break;
  }
  default:
    return;
  }
  mInstructions.erase(mInstructions.begin());
}

inline void CAutoMapperMP1::UpdateLoopedSound(CAudioHandle& handle, CObjectId sound, bool play) {
  if (play) {
    if (!handle.IsValid()) {
      handle = NMP1AudioUtils::CSfxManager::SfxStart(sound, 0x7f, 0x40, true, 0x7f, true, 0);
    }
  } else {
    handle.Stop();
    handle.SetNull();
  }
}

void CAutoMapperMP1::ProcessPlayerControllerInput(const CStateManager& mgr, const CFinalInput& input) {
  if (IsFullyInMapScreen()) {
    Map().ProcessInput(mgr, mController, input);
    mRotationIcon = EStickIcon(NMapUtilsMP1::get_rotation_icon(mgr));
    UpdateLoopedSound(mRotateSound, NMP1AudioSounds::SFXmap_x_rotate_00_looped, mRotationIcon != kSI_Idle);
    const NMapUtilsMP1::EZoomState zoom = NMapUtilsMP1::get_zoom_state(mgr);
    mZoomOutIcon = zoom == NMapUtilsMP1::kZS_Out || zoom == NMapUtilsMP1::kZS_Both ? kBI_Pressed : kBI_Idle;
    mZoomInIcon = zoom == NMapUtilsMP1::kZS_In || zoom == NMapUtilsMP1::kZS_Both ? kBI_Pressed : kBI_Idle;
    UpdateLoopedSound(mZoomSound, NMP1AudioSounds::SFXmap_x_zoom_lp_00_looped,
                      zoom == NMapUtilsMP1::kZS_In || zoom == NMapUtilsMP1::kZS_Out);
    mPanIcon = EStickIcon(NMapUtilsMP1::get_pan_icon(mgr));
    UpdateLoopedSound(mPanSound, NMP1AudioSounds::SFXmap_x_pan_lp_00_looped, mPanIcon != kSI_Idle);
  }
  const bool pressed = is_pressed(mgr, input, NControlCommands::kC_MapSwitchView);
  if (mLastState == NGuiMapFormat::kS_Universe) {
    if (pressed) {
      const CMapWorldData& world = mController.GetMapDataByIndex(mController.GetFocusWorldIndex());
      if (world.GetWorldAssetId() == gpGameState->GetCurrentWorldId()) {
        mController.SetSelectedAreaAssetId(CObjectId::Invalid());
        mController.SetSelectionMode(4);
        mController.UpdateSelectedWorldData(mgr, Map().RenderState());
        BeginMapperStateTransition(NGuiMapFormat::kS_WorldMap, mgr);
      } else {
        mEnteringWorld = true;
        TryEnterMapWorld(mgr);
      }
    }
  } else if (mLastState == NGuiMapFormat::kS_WorldMap && pressed && mLeaveState == kLS_Stay &&
             mController.CanEnter()) {
    mController.SetSelectionMode(4);
    mController.UpdateSelectedUniverseData(mgr, Map().RenderState());
    BeginMapperStateTransition(NGuiMapFormat::kS_Universe, mgr);
  }
  mSwitchPressed = pressed;
}

bool CAutoMapperMP1::CanLeaveMapScreenImmediately(const CStateManager& mgr) const {
  if (!mInstructions.empty() || mInterpolator.IsInterpolating()) {
    return false;
  }
  if (IsInState(NGuiMapFormat::kS_Universe)) {
    return true;
  }
  return mState == NGuiMapFormat::kS_WorldMap && mController.GetFocusWorld() == GameLogicMP1(mgr).GetWorld() &&
         mLastState == NGuiMapFormat::kS_WorldMap;
}

void CAutoMapperMP1::CollapseMapToLeaveMapScreen(const CStateManager&) {
  if (mState == NGuiMapFormat::kS_Universe) {
    mLeaveState = kLS_Leave;
    return;
  }
  mLeaveState = kLS_Collapse;
  mLastRenderState = Map().RenderState();
  CMapRenderState& state = Map().RenderState();
  state.mAreaPoint =
      NMapUtilsMP1::get_area_point_of_interest(mController.GetFocusWorld(), mController.GetPlayerAreaAssetId()) +
      mController.GetUniverseOffsetForWorld(mController.GetFocusWorldIndex());
  state.mPointInterpolation = CMapRenderState::kI_Linear;
  mInterpolator.Start(0.25f);
}

void CAutoMapperMP1::BeginMapperStateTransition(NGuiMapFormat::EState state, const CStateManager& mgr) {
  if (mState == state) {
    return;
  }
  if (state == NGuiMapFormat::kS_MiniMap || mState == NGuiMapFormat::kS_MiniMap) {
    NMP1AudioUtils::CSfxManager::KillAll(NMP1AudioUtils::CSfxManager::kSC_PauseScreen);
  }
  mLastState = mState;
  mState = state;
  mInterpolator.Start(mMaps[state]->GetTransitionTime(*mMaps[mLastState]));
  mLastRenderState = static_cast< const IMapMP1& >(*mMaps[mLastState]).GetRenderState();
  Map().BuildRenderState();
  if (state == NGuiMapFormat::kS_WorldMap && mLastState == NGuiMapFormat::kS_MiniMap) {
    mController.UpdateUniversePlayerIndices(Map().RenderState());
    mController.SetSelectedAreaAssetId(mgr.AreaManager()->GetCurrentAreaAssetId());
    const rstl::ncrc_ptr< CMapAreaMP1 > area = mController.GetSelectedMapArea();
    if (area.get() != nullptr) {
      const int index = area->GetAreaIndex();
      mMaps[NGuiMapFormat::kS_WorldMap]->RenderState().xb8_[0] = index;
    }
  } else if (state == NGuiMapFormat::kS_MiniMap && mLastState == NGuiMapFormat::kS_WorldMap) {
    mController.UpdateSelectedWorldData(mgr, Map().RenderState());
    mBeacons.clear();
  } else if (state == NGuiMapFormat::kS_Universe && mLastState == NGuiMapFormat::kS_WorldMap) {
    play_sound(NMP1AudioSounds::SFXui_x_univmap_00_oneshot);
  } else if (state == NGuiMapFormat::kS_WorldMap && mLastState == NGuiMapFormat::kS_Universe) {
    play_sound(NMP1AudioSounds::SFXui_x_univmap_01_oneshot);
  } else if (state == NGuiMapFormat::kS_MiniMap && mLastState == NGuiMapFormat::kS_Universe) {
    mController.SetFocusWorld(mController.GetPlayerWorld(), true);
    mController.UpdateSelectedWorldData(mgr, Map().RenderState());
    mBeacons.clear();
  }
}

void CAutoMapperMP1::OnNewInGameGuiState(NInGameGuiStatesMP1::EInGameGuiState state, const CStateManager& mgr) {
  if (state == NInGameGuiStatesMP1::kIGGS_MapScreen) {
    const IWorldMP1* const world = mController.GetFocusWorld();
    NMapUtilsMP1::init_auto_pilot_instructions(world != nullptr ? world->IGetWorldAssetId() : CObjectId::Invalid(), 1.f,
                                               mInstructions, mBeacons);
    BeginMapperStateTransition(NGuiMapFormat::kS_WorldMap, mgr);
    mMapScreen.reset(NEW TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_MapScreen")));
    mMapScreen->Lock();
  } else {
    if (mLastState == NGuiMapFormat::kS_Universe || mController.GetFocusWorld() == GameLogicMP1(mgr).GetWorld()) {
      BeginMapperStateTransition(NGuiMapFormat::kS_MiniMap, mgr);
      mLeaveState = kLS_Stay;
    }
    mPanSound.Stop();
    mPanSound.SetNull();
    mZoomSound.Stop();
    mZoomSound.SetNull();
    mRotateSound.Stop();
    mRotateSound.SetNull();
  }
}

const CObjectId& CAutoMapperMP1::GetCurrWorldAssetId() const {
  const IWorldMP1* const world = mController.GetFocusWorld();
  return world != nullptr ? world->IGetWorldAssetId() : gkInvalidAssetId;
}

bool CAutoMapperMP1::WantsToLeaveMapScreen(const CStateManager& mgr) const {
  return mLeaveState == kLS_Leave && CanLeaveMapScreenImmediately(mgr);
}

const CObjectId& CAutoMapperMP1::GetFocusAreaAssetId() const { return mController.GetPlayerAreaAssetId(); }
