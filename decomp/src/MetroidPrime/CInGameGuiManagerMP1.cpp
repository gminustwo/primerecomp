#include "MetroidPrime/CInGameGuiManagerMP1.hpp"

#include "GuiSys/CGuiCamera.hpp"
#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiMapWindow.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Cameras/CCameraManagerMP1.hpp"
#include "MetroidPrime/Cameras/CFirstPersonCameraMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "libm.h"

#define NEW new ("NA", nullptr)

extern const float gkBallDeathTime; // both of CPlayerMP1
extern const float gkFirstPersonDeathTime;

namespace {

const CColor4f skBlack(0.f, 0.f, 0.f, 1.f);
const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);

const char* const skGlobalTokens[] = {
    "TEXT_InGame",
    "TEXT_Pickups",
    "TEXT_RHSsystem",
    "TEXT_TutorialText",
    "TEXT_ScansChozoLore",
    "TEXT_ScansChozoRuins",
    "TEXT_ScansGameMechanics",
    "TEXT_ScansIceWorld",
    "TEXT_ScansIntroLevel",
    "TEXT_ScansLavaWorld",
    "TEXT_ScansMines",
    "TEXT_ScansOverWorld",
    "TEXT_ScansSpacePirateLog",
    "TEXT_CrashedShipAreaNames",
    "TEXT_CraterAreaNames",
    "TEXT_IceWorldAreaNames",
    "TEXT_IntroLevelAreaNames",
    "TEXT_LavaWorldAreaNames",
    "TEXT_MinesWorldAreaNames",
    "TEXT_OverWorldAreaNames",
    "TEXT_RuinsWorldAreaNames",
    "TEXT_WorldNames",
    "TEXT_Subtitles",
    "TEXT_Ship-S",
};
const char* const skFontTokens[] = {"FONT_Deface"};

// The messages about the pointer: how to use it, then that it is in use or that it isn't.
const uint skPointerMessage = 0x56d3fb2a;
const uint skPointerAcceptedMessage = 0x32b4e9b0;
const uint skPointerTimedOutMessage = 0xcc994172;

// The lights around the widgets. The names are guesses.
const CDataEnumValue skInGameLights(NCOMPILE_TIME_CRC32::crc32guid("d7c1d1a8-d9ac-491a-9e96-361f6ab01294"));
const CDataEnumValue skPauseLights[] = { // from the map screen on
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("4da181bb-22be-4dae-a0b0-30712db44898")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("75f8f1b4-d011-4e02-9c18-4d58a81de1e0")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("1d6d36d5-b15d-460c-a30b-659fa455a527")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("a455775c-cbfb-483f-a59f-60f07d5d3ff5")),
    CDataEnumValue(NCOMPILE_TIME_CRC32::crc32guid("a171d345-9487-4843-b30c-1f4bf66c4f4c")),
};

bool sDeathStaticDrawn; // over what was drawn last; guess

inline void AddLocked(rstl::vector< CToken >& tokens, const char* name) {
  CToken token(static_cast< const CToken& >(gpResourceStore->GetObj(name)));
  token.Lock();
  tokens.push_back(token);
}

template < typename T >
inline bool HaveLoaded(const T& tokens) {
  for (const CToken& token : tokens) {
    if (!token.HasLoaded()) {
      return false;
    }
  }
  return true;
}

inline void ReserveByDoubling(rstl::vector< CToken >& tokens, ulong count) {
  if (count > ulong(tokens.capacity())) {
    ulong capacity = ulong(tokens.capacity() == 0 ? 1 : tokens.capacity() * 2);
    while (capacity < count) {
      capacity *= 2;
    }
    tokens.reserve(capacity);
  }
}

} // namespace

CInGameGuiManagerMP1::CInGameGuiManagerMP1()
: mPreloadGroup(gpResourceStore->GetObj("PreloadGui_DGRP"))
, mLoadPhase(kLP_LoadDepsGroup)
, mRandom(1234)
, mDependencyGroups(BuildMyDependencyGroups())
, mFadeFilter(NCameraFilterMP1::CCameraFilterPass::kSGT_Gui)
, mHudMessage(0)
, mHudMessageTime(0.f)
, mHudMessageLargeText(false)
, mHudMessageSound(CObjectId::Invalid())
, mMapWindow(nullptr)
, mHudCamera(nullptr)
, mHudFunctional(nullptr)
, mWidgetOrientation(CQuaternion::sNoRotation)
, mWidgetPosition(CVector3f::skZeroVector)
, x294_(CQuaternion::sNoRotation)
, x2a4_(CVector3f::skZeroVector)
, mWidgetTransform(CTransform4f::skIdentity)
, mPrevState(NInGameGuiStatesMP1::kIGGS_Zero)
, mNextState(NInGameGuiStatesMP1::kIGGS_Zero)
, mPointerMessage(kPM_None)
, mPointerHeldTime(0.f)
, mPointerMessageTime(0.f)
, mBillboardExtent(0, 0)
, mBillboardOffset(0, 0)
, mBillboardAlpha(0.f)
, mBillboardText(CGuiTextProperties(gpTweakGui->GetBillboardFont(), true, true, NGuiUtils::kJH_Left,
                                    NGuiUtils::kJV_Bottom, gpTweakGui->GetBillboardTextScale(),
                                    gpTweakGui->GetBillboardFontColor(), gpTweakGui->GetBillboardOutlineColor(),
                                    skWhite, gpTweakGui->GetBillboardOutlineSize(),
                                    CVector2i(COsContext::GetScreenWidth(), COsContext::GetScreenHeight()),
                                    CVector2i(COsContext::GetScreenWidth(), COsContext::GetScreenHeight()),
                                    CVector2i::skZeroVector, false))
, mHelmetVisMode(gpTweakGui->GetHelmetVisMode())
, mEnableTargetingManager(gpTweakGui->GetEnableTargetingManager())
, mEnableAutoMapper(gpTweakGui->GetEnableAutoMapper())
, mHudVisMode(gpTweakGui->GetHudVisMode())
, mEnablePlayerVisor(gpTweakGui->GetEnablePlayerVisor())
, mVisorStaticAlpha(CPlayerMP1::skDefaultHudEnabledFactor)
, mPlayerAlive(true)
, mDeferredTransition(false)
, mInSaveUI(true) {
  mPreloadGroup.Lock();
  mBillboardText.SetNoDepthTest(true);
  mBillboardText.SetX6cX(4);
  mGlobalTokens.reserve(ulong(sizeof(skGlobalTokens) / sizeof(skGlobalTokens[0])));
  for (const char* name : skGlobalTokens) {
    AddLocked(mGlobalTokens, name);
  }
  mFontTokens.reserve(ulong(sizeof(skFontTokens) / sizeof(skFontTokens[0])));
  for (const char* name : skFontTokens) {
    AddLocked(mFontTokens, name);
  }
}

CInGameGuiManagerMP1::TGroupTokens CInGameGuiManagerMP1::BuildMyDependencyGroups() {
  static const char* const skGroups[] = {
      "InventorySuitPower_DGRP", "InventorySuitVaria_DGRP",   "InventorySuitGravity_DGRP",
      "InventorySuitPhazon_DGRP", "SamusBallANCS_DGRP",       "SamusSpiderBallANCS_DGRP",
      "PauseScreenDontDump_DGRP", "PauseScreenDump_DGRP",
  };
  TGroupTokens groups;
  for (const char* name : skGroups) {
    TGroupToken group(gpResourceStore->GetObj(name));
    group.Lock();
    groups.push_back(group);
  }
  return groups;
}

CInGameGuiManagerMP1::~CInGameGuiManagerMP1() {}

void CInGameGuiManagerMP1::InitializeDumpableARAMTextures() {
  mExtraGroups = rstl::vector< TGroupToken >();
  const rstl::vector< CObjectTag >& dump = mDependencyGroups[7].GetT()->GetObjects();
  const rstl::vector< CObjectTag >& dontDump = mDependencyGroups[6].GetT()->GetObjects();
  mPauseResources.clear();
  mPauseResources.reserve(ulong(dontDump.size() + dump.size()));
  for (const CObjectTag& tag : dump) {
    mPauseResources.push_back(gpResourceStore->GetObj(tag));
  }
  for (const CObjectTag& tag : dontDump) {
    mPauseResources.push_back(gpResourceStore->GetObj(tag));
  }
}

bool CInGameGuiManagerMP1::AreAllDependencyGroupsLoaded() const {
  return HaveLoaded(mDependencyGroups) && HaveLoaded(mExtraGroups);
}

bool CInGameGuiManagerMP1::AreAllGlobalTokensLoaded() const {
  return HaveLoaded(mGlobalTokens) && HaveLoaded(mFontTokens);
}

bool CInGameGuiManagerMP1::CheckBaseLoadComplete() const {
  return HaveLoaded(mDependencyGroups) && HaveLoaded(mExtraGroups) && HaveLoaded(mGlobalTokens) &&
         HaveLoaded(mFontTokens);
}

bool CInGameGuiManagerMP1::CheckLoadComplete(CStateManager& mgr) {
  switch (mLoadPhase) {
  case kLP_LoadDepsGroup: {
    if (!mPreloadGroup.HasLoaded()) {
      return false;
    }
    const rstl::vector< CObjectTag >& tags = mPreloadGroup.GetT()->GetObjects();
    mPreloadTokens.reserve(ulong(tags.size()));
    for (const CObjectTag& tag : tags) {
      CToken token = gpResourceStore->GetObj(tag);
      token.Lock();
      mPreloadTokens.push_back(token);
      if (tag.GetType() == __builtin_bswap32(NTextureFormat::k4CC_TextureAsset.GetValue()) ||
          tag.GetType() == __builtin_bswap32(NModelFormat::k4CC_ModelAsset.GetValue())) {
        ReserveByDoubling(mPreloadTextures, ulong(mPreloadTextures.size()) + 1);
        mPreloadTextures.push_back(token);
      }
    }
    mPreloadGroup.Unlock();
    mLoadPhase = kLP_PreLoadDeps;
  }
    [[fallthrough]];
  case kLP_PreLoadDeps:
    if (!HaveLoaded(mPreloadTokens)) {
      return false;
    }
    mLoadPhase = kLP_LoadHud;
    mPlayerVisor.reset(NEW CPlayerVisorMP1(mgr));
    mSamusHud.reset(NEW CSamusHudMP1(mgr));
    mAutoMapper.reset(NEW CAutoMapperMP1(mgr));
    mPauseScreenBackground.reset(NEW CPauseScreenBackgroundMP1());
    mSamusReflection.reset(NEW CSamusFaceReflectionMP1(mgr));
    [[fallthrough]];
  case kLP_LoadHud:
    if (!CheckBaseLoadComplete() || !mSamusHud->CheckLoadComplete(mgr) || !mAutoMapper->CheckLoadComplete()) {
      return false;
    }
    mPreloadTokens = rstl::vector< CToken >();
    InitializeDumpableARAMTextures();
    mMapWindow = static_cast< CGuiMapWindow* >(
        mSamusHud->GetBaseHudFrame()->FindWidget(rstl::string_l("mapwindow_automapper")));
    mHudCamera = mSamusHud->GetBaseHudFrame()->GetFrameCamera();
    mHudFunctional = mSamusHud->GetBaseHudFrame()->FindWidget(rstl::string_l("basewidget_functional"));
    mWidgetOrientation = CQuaternion::FromMatrix(mMapWindow->GetWorldTransform());
    mWidgetPosition = mMapWindow->GetWorldTransform().GetTranslation();
    x294_ = CQuaternion::sNoRotation;
    x2a4_ = CVector3f::skZeroVector;
    mWidgetTransform = CTransform4f(mWidgetOrientation.BuildTransform(), mWidgetPosition);
    mAutoMapper->Init(mgr, *mSamusHud->GetBaseHudFrame()->GetFrameCamera(), mWidgetOrientation, mWidgetPosition,
                      mMapWindow->GetPoints());
    BeginStateTransition(NInGameGuiStatesMP1::kIGGS_InGame, mgr);
    mLoadPhase = kLP_Done;
    [[fallthrough]];
  case kLP_Done:
    mSamusHud->Touch(mgr);
    return true;
  }
  return false;
}

void CInGameGuiManagerMP1::BeginStateTransition(EInGameGuiState state, const CStateManager& mgr) {
  if (mNextState == state) {
    return;
  }
  mPrevState = mNextState;
  mNextState = state;
  switch (state) {
  case NInGameGuiStatesMP1::kIGGS_PauseHUDMessage:
    mMessageScreen.reset(NEW CMessageScreenMP1(mHudMessage, mHudMessageTime, mHudMessageLargeText));
    break;
  case NInGameGuiStatesMP1::kIGGS_PauseSaveGame:
    mSaveUI.reset(NEW CSaveGameInterfaceMP1(CSaveGameInterfaceMP1::kM_SaveStation));
    break;
  case NInGameGuiStatesMP1::kIGGS_InGame:
    NMP1AudioUtils::CSfxManager::SetChannel(NMP1AudioUtils::CSfxManager::kSC_Game);
    mSaveUI.reset(nullptr);
    break;
  default:
    if (mPrevState <= NInGameGuiStatesMP1::kIGGS_InGame) {
      mDeferredTransition = true;
    }
    break;
  }
  mPauseScreenBackground->OnNewInGameGuiState(state, mgr, mHudMessageSound);
  mHudMessageSound = CObjectId::Invalid();
  if (!mDeferredTransition) {
    DoBeginStateTransition(mgr);
  }
}

void CInGameGuiManagerMP1::StartFadeIn() {
  mFadeFilter.SetFilter(NCameraFilterMP1::CCameraFilterPass::kFT_Multiply,
                        NCameraFilterMP1::CCameraFilterPass::kFS_Fullscreen, 0.f, skBlack,
                        rstl::optional_object< CToken >(),
                        rstl::optional_object< NCameraFilterMP1::SRadialGradientColorData >());
  mFadeFilter.DisableFilter(0.5f);
}

void CInGameGuiManagerMP1::Draw(const CStateManager& mgr) const {
  typedef NCameraFilterMP1::CCameraFilterPass CPass;

  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  CGuiRenderCommandState& gui = *logic.GuiRenderCommandState();
  if (mBillboardAlpha > 0.f) {
    const int halfWidth = COsContext::GetScreenWidth() / 2;
    const int halfHeight = COsContext::GetScreenHeight() / 2;
    int x = 0;
    int y = 48;
    if (!(mBillboardOffset == CVector2i::skZeroVector)) {
      x = mBillboardOffset.GetX() + 240;
      y = mBillboardOffset.GetY() - halfHeight + 350;
    }
    const float scale = mBillboardText.GetTextScale();
    const CTransform4f xf = CTransform4f::Translate(CVector3f(float(x), float(y), -0.f)) *
                            CTransform4f::Scale(CVector3f(scale, scale, 1.f));
    const CAABox box(CVector3f(float(-halfWidth), float(-halfHeight), -1.f),
                     CVector3f(float(halfWidth), float(halfHeight), 1.f));
    const SDepthModeState depth(kDM_Always);
    const SBlendModeState blend(kBM_Alpha);
    mBillboardText.HUDRenderOrtho(*logic.GuiRenderCommandState(), box, xf, CColor4f(1.f, 1.f, 1.f, mBillboardAlpha),
                                  depth, blend);
  }

  const float staticAlpha = logic.GetPlayerDeadAlpha(CStateManagerGameLogicMP1::kPDA_FirstPerson);
  const float deathTime = logic.GetPlayer()->GetDeathTime();
  const bool inCinematic = logic.GetCameraManager()->IsInCinematicCamera();
  const bool drawVisor = !inCinematic && !mPauseScreenBackground->IsBlurred() &&
                         IsInOrTransitioningTo(NInGameGuiStatesMP1::kIGGS_InGame);
  const bool targeting = mEnableTargetingManager != 0;
  const bool scanVisor = logic.GetPlayerState()->GetActiveVisor(mgr) == CPlayerStateMP1::kPV_Scan;
  if (mPauseScreenBackground->IsGameDraw()) {
    mSamusHud->GetTargetingManager().Draw(mgr, true);
    if (drawVisor) {
      if (mEnablePlayerVisor != 0) {
        if (logic.GetPlayer()->GetCameraState() == CPlayerMP1::kCS_FirstPerson) {
          mSamusHud->DrawVisorOverlay(mgr, mFaceplateDecoration);
        }
        mPlayerVisor->Draw(mgr, targeting && scanVisor ? &mSamusHud->GetTargetingManager() : nullptr);
      }
      mSamusReflection->Draw(mgr);
      CSamusHudMP1::TDrawFilters filters;
      filters.Set(CSamusHudMP1::kHDF_Unknown0, mHudVisMode != 0);
      filters.Set(CSamusHudMP1::kHDF_Unknown2, CSamusFaceReflectionMP1::sFaceReflectionMode == 0);
      if (staticAlpha > 0.f) {
        filters.Set(CSamusHudMP1::kHDF_Unknown1, true);
        sDeathStaticDrawn = false;
      }
      mSamusHud->Draw(mgr, (1.f - staticAlpha) * mVisorStaticAlpha, uint(mHelmetVisMode), filters);
      if (!scanVisor && targeting) {
        mSamusHud->DrawTargetingReticle(mgr);
      }
    } else {
      mSamusReflection->Draw(mgr);
      mSamusHud->SetupHUDTransformDataForTransition(mgr);
    }
  } else if (staticAlpha > 0.f && !sDeathStaticDrawn) {
    CPass::DrawFilter(mgr, 1, *logic.GetStreamedGeometry(), CPass::kFT_Blend, CPass::kFS_RandomStatic,
                      CColor4f(1.f, 1.f, 1.f, staticAlpha), rstl::optional_object< CToken >(), 1.f);
    sDeathStaticDrawn = true;
  }

  // Behind the map, unless a pause screen's picture has to hide it.
  bool backgroundFirst = false;
  if (((mPrevState <= NInGameGuiStatesMP1::kIGGS_InGame && mNextState <= NInGameGuiStatesMP1::kIGGS_InGame) ||
       IsInOrTransitioningTo(NInGameGuiStatesMP1::kIGGS_MapScreen)) &&
      !mPauseScreenBackground->IsBlurred()) {
    mPauseScreenBackground->Draw(mgr);
    backgroundFirst = true;
  }
  if (!inCinematic && mEnableAutoMapper != 0 &&
      (mPauseScreenBackground->IsGameDraw() || IsInOrTransitioningTo(NInGameGuiStatesMP1::kIGGS_MapScreen))) {
    const CGuiFrame& frame = *mSamusHud->GetBaseHudFrame();
    const CGuiWidget* const camera = frame.GetFrameCamera();
    camera->Draw(frame, gui, CGuiWidgetDrawParms(0.f, CVector3f::skZeroVector, false));
    mAutoMapper->Draw(mgr);
  }
  if (!backgroundFirst) {
    mPauseScreenBackground->Draw(mgr);
  }

  if (!inCinematic && mHelmetVisMode != 0) {
    mSamusHud->DrawHelmet(mgr, mPauseScreen.get() != nullptr ? mPauseScreen->GetOutOfHelmetFactor() : 0.f);
  }
  if (mSaveUI.get() != nullptr) {
    mSaveUI->Draw(gui);
  }
  if (mMessageScreen.get() != nullptr) {
    mMessageScreen->Draw(gui);
  }
  if (mPauseScreen.get() != nullptr) {
    mPauseScreen->Draw(gui, *logic.RenderCommandState());
  }
  mFadeFilter.Draw(mgr, 2);

  const float duration = logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed
                             ? gkFirstPersonDeathTime
                             : gkBallDeathTime;
  const float start = duration - 0.5f - 0.5f - 1.f;
  if (deathTime > start) {
    const float time = (deathTime - start) / (duration - start);
    const float t = CMath::Clamp(0.f, time, 1.f);
    const float color = cosf(powf(time, 5.f) * 1.5707964f);
    const float alpha = CMath::FastMax(0.f, (t - 0.1f) / 0.9f);
    CPass::DrawFilter(mgr, 2, *logic.GetStreamedGeometry(), CPass::kFT_Blend, CPass::kFS_RandomStatic,
                      CColor4f(1.f, 1.f, 1.f, t), rstl::optional_object< CToken >(), 1.f);
    CPass::DrawFilter(mgr, 1, *logic.GetStreamedGeometry(), CPass::kFT_Blend, CPass::kFS_Fullscreen,
                      CColor4f(0.f, color, color, alpha), rstl::optional_object< CToken >(), 1.f);
    CPass::DrawFilter(mgr, 2, *logic.GetStreamedGeometry(), CPass::kFT_Blend, CPass::kFS_PlayerDeathEffect,
                      CColor4f(1.f, 1.f, 1.f, t), rstl::optional_object< CToken >(), 1.f);
  }
}

bool CInGameGuiManagerMP1::IsGamePaused() const {
  return mPrevState > NInGameGuiStatesMP1::kIGGS_InGame || mNextState > NInGameGuiStatesMP1::kIGGS_InGame;
}

void CInGameGuiManagerMP1::PreRender(CStateManager& mgr, bool active) {
  if (mPauseScreen.get() != nullptr) {
    mPauseScreen->PreRender(mgr);
  }
  if (active) {
    mSamusReflection->PreRender(mgr);
  }
  if (!mPauseScreenBackground->IsGameDraw()) {
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    logic.RenderCommandState()->SetGameRenderState(
        kGR_MP1, logic.GetPlayerState()->GetActiveVisor(mgr), logic.GetDesiredPauseScreen(),
        logic.GetCameraManager()->GetDefaultVerticalFOVForCurrentCameraType());
  }
}

void CInGameGuiManagerMP1::Update(CStateManager& mgr, float dt, CArchitectureQueue& queue, bool active) {
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  TryDestroyAreaTexturesIfNecessary(mgr);

  if (mBillboardAlpha == 0.f) {
    mBillboardText.ReleaseSceneNodeProxies();
  }
  if (logic.GetBillboardTexture().compare(mBillboardTexture) != 0) {
    if (!mBillboardText.HaveValidTextSceneNode() || !logic.GetBillboardTexture().empty()) {
      mBillboardTexture = logic.GetBillboardTexture();
      mBillboardExtent = logic.GetBillboardExtent();
      mBillboardOffset = logic.GetBillboardOffset();
      if (!mBillboardTexture.empty()) {
        const bool centered = mBillboardOffset == CVector2i(0, 0);
        mBillboardAlpha = centered ? 1.f : 1.1920929e-07f;
        mBillboardText.SetFontName(gpTweakGui->GetBillboardFont());
        if (centered) {
          mBillboardText.SetFontColor(skWhite);
          mBillboardText.SetOutlineColor(skBlack);
        } else {
          mBillboardText.SetFontColor(gpTweakGui->GetBillboardFontColor());
          mBillboardText.SetOutlineColor(gpTweakGui->GetBillboardOutlineColor());
        }
        mBillboardText.SetJustification(centered ? NGuiUtils::kJH_Center : NGuiUtils::kJH_Left);
        mBillboardText.SetTextByStringId(mBillboardTexture.data(), false, CGuiTextSupport::kFR_No);
        mBillboardText.CheckAndRebuildTextSceneNode(*gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
                                                    mgr.SceneManager()->GetMasterScene(),
                                                    NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
      }
    } else if (logic.GetBillboardExtent() == CVector2i::skZeroVector) {
      mBillboardTexture = rstl::string();
      mBillboardExtent = logic.GetBillboardExtent();
      mBillboardAlpha = 0.f;
    } else {
      mBillboardAlpha = CMath::NeonMax(mBillboardAlpha - dt, 0.f);
    }
  } else if (!mBillboardTexture.empty() && mBillboardText.HaveValidTextSceneNode()) {
    mBillboardAlpha = CMath::NeonMin(mBillboardAlpha + dt, 1.f);
  }

  if (active) {
    const float staticAlpha = logic.GetPlayer()->GetVisorStaticAlpha();
    if (staticAlpha != mVisorStaticAlpha &&
        TCastToPtr< CFirstPersonCameraMP1 >(logic.GetCameraManager()->GetCurrentCamera(mgr)) != nullptr &&
        __builtin_fabsf(staticAlpha - mVisorStaticAlpha) < 0.5f) {
      if (mVisorStaticAlpha == 0.f) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_hudon_00_oneshot, 127, 64, true, 127, false, 0);
      } else if (mVisorStaticAlpha == 1.f) {
        NMP1AudioUtils::CSfxManager::SfxStart(NMP1AudioSounds::SFXui_x_hudoff_00_oneshot, 127, 64, true, 127, false,
                                              0);
      }
    }
    mVisorStaticAlpha = staticAlpha;
    UpdateVisorOverlay(logic);
    mSamusReflection->Update(dt, mgr, mRandom);
    if (mEnablePlayerVisor != 0) {
      mPlayerVisor->Update(dt, mgr);
    }
    mSamusHud->Update(dt, mgr, uint(mHelmetVisMode), mHudVisMode != 0, mEnableTargetingManager != 0);
    mSamusHud->SetScanWindowColor(mPlayerVisor->GetScanWindowColor(mgr));
  }
  UpdateAutomapper(dt, mgr);
  mPauseScreenBackground->Update(dt, mgr, true);

  if (mSaveUI.get() != nullptr) {
    const CSaveGameInterfaceMP1::EResult result = mSaveUI->Update(mgr, dt);
    if (result != CSaveGameInterfaceMP1::kR_None) {
      mInSaveUI = result == CSaveGameInterfaceMP1::kR_Saved;
      BeginStateTransition(NInGameGuiStatesMP1::kIGGS_InGame, mgr);
    }
  } else if (mMessageScreen.get() != nullptr) {
    if (!mMessageScreen->Update(mgr, dt, mPauseScreenBackground->GetPauseFactor())) {
      BeginStateTransition(NInGameGuiStatesMP1::kIGGS_InGame, mgr);
    }
  }
  if (mPauseScreen.get() != nullptr) {
    mSamusHud->PausedUpdate(mgr, dt, mPauseScreen->GetOutOfHelmetFactor(), 5.f);
    mPauseScreen->Touch(mgr);
    mPauseScreen->Update(mgr, mRandom, dt, queue);
    if (mPrevState == mNextState) {
      if (mPauseScreen->WantsToEnterMapScreen()) {
        BeginStateTransition(NInGameGuiStatesMP1::kIGGS_MapScreen, mgr);
      } else if (mPauseScreen->WantsToEnterGameplay()) {
        BeginStateTransition(NInGameGuiStatesMP1::kIGGS_InGame, mgr);
      }
    }
  }
  mSamusHud->Touch(mgr);
  mPlayerVisor->Touch(*gpResourceStore, CObjectId::Invalid(), mgr.SceneManager()->GetMasterScene());
  mAutoMapper->Touch(*gpResourceStore, CObjectId::Invalid(), mgr);

  if (mPrevState != mNextState) {
    if ((!mAutoMapper->IsTransitioning() || mEnableAutoMapper == 0) && mPauseScreenBackground->IsNotTransitioning()) {
      TryCompleteStateTransition(queue);
    }
  } else {
    switch (mPointerMessage) {
    case kPM_Show:
      logic.EnterMessageScreen(skPointerMessage, 0.5f, false, CObjectId::Invalid());
      mPointerMessageTime = 0.f;
      mPointerMessage = kPM_Shown;
      mPointerHeldTime = 0.f;
      break;
    case kPM_Shown:
      if (mMessageScreen.get() != nullptr) {
        mPointerMessageTime += dt;
        if (mPointerMessageTime >= 10.f) {
          mMessageScreen->Exit();
          mPointerMessage = kPM_TimedOut;
        }
      } else {
        mPointerMessage = kPM_None;
      }
      break;
    case kPM_Accepted:
      logic.EnterMessageScreen(skPointerAcceptedMessage, 0.5f, false, CObjectId::Invalid());
      mPointerMessage = kPM_None;
      break;
    case kPM_TimedOut:
      logic.EnterMessageScreen(skPointerTimedOutMessage, 0.5f, false, CObjectId::Invalid());
      mPointerMessage = kPM_None;
      break;
    default:
      break;
    }
  }
  mFadeFilter.Update(dt);

  float viewportX = 1.f;
  float viewportY = 1.f;
  if (!logic.GetCameraManager()->IsInCinematicCamera()) {
    const float hudX = mSamusHud->GetViewportScaleX();
    const float visorX = mPlayerVisor->GetDesiredViewportScaleX(mgr);
    viewportX = hudX < visorX ? hudX : visorX;
    const float hudY = mSamusHud->GetViewportScaleY();
    const float visorY = mPlayerVisor->GetDesiredViewportScaleY(mgr);
    viewportY = hudY < visorY ? hudY : visorY;
  }
  logic.SetViewportScale(viewportX, viewportY);

  mPlayerAlive = logic.GetPlayerState()->IsPlayerAlive();
  const EColorAssistMode colorAssist = EColorAssistMode(gpGameState->GetGameOptions().GetColorAssistMode());
  if (mSamusHud.get() != nullptr) {
    mSamusHud->SetColorAssistModeForTextPanes(colorAssist);
  }
  if (mPauseScreen.get() != nullptr) {
    mPauseScreen->SetColorAssistModeForTextPanes(colorAssist);
  }
  if (mMessageScreen.get() != nullptr) {
    mMessageScreen->SetColorAssistModeForTextPanes(colorAssist);
  }
}

void CInGameGuiManagerMP1::TryDestroyAreaTexturesIfNecessary(const CStateManager& mgr) {
  if (mDeferredTransition && !mPauseScreenBackground->IsGameDraw()) {
    mDeferredTransition = false;
    DoBeginStateTransition(mgr);
  }
}

void CInGameGuiManagerMP1::UpdateVisorOverlay(const CStateManagerGameLogicMP1& logic) {
  const CPlayerMP1::CVisorSteam& steam = logic.GetPlayer()->GetVisorSteam();
  mFaceplateDecoration.SetVisorOverlay(steam.GetTexture(), CColor4f(1.f, 1.f, 1.f, steam.GetAlpha()));
}

void CInGameGuiManagerMP1::UpdateAutomapper(float dt, const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const CPlayerStateMP1* const playerState = logic.GetPlayerState();
  const float visorFactor =
      playerState->GetCurrentVisor() == CPlayerStateMP1::kPV_Combat ? playerState->GetVisorTransitionFactor() : 0.f;
  const float ballFactor = gpTweakGui->GetShowAutomapperInMorphball() ||
                                   logic.GetPlayer()->GetMorphballTransitionState() == CPlayerMP1::kMS_Unmorphed
                               ? 1.f
                               : 0.f;
  const float alpha = (1.f - logic.GetPlayerDeadAlpha(CStateManagerGameLogicMP1::kPDA_FirstPerson)) *
                      (mSamusHud->GetMapCursorAlpha() * (mVisorStaticAlpha * visorFactor * ballFactor));

  bool visible = false;
  if (!logic.GetCameraManager()->IsInCinematicCamera() &&
      logic.GetDesiredPauseScreen() != CStateManagerGameLogicMP1::kPS_SaveGame &&
      logic.GetDesiredPauseScreen() != CStateManagerGameLogicMP1::kPS_MessageScreen && mEnableAutoMapper != 0) {
    visible = (!(__builtin_fabsf(alpha) < 1e-5f) && mPauseScreenBackground->IsGameDraw()) ||
              IsInOrTransitioningTo(NInGameGuiStatesMP1::kIGGS_MapScreen);
  }
  mAutoMapper->Update(dt, mgr, *mSamusHud->GetBaseHudFrame()->GetFrameCamera(), alpha, visible);
  if (mAutoMapper->GetState() != NGuiMapFormat::kS_MiniMap) {
    mSamusHud->PausedUpdate(mgr, dt, 0.f, 2.f);
  }
}

void CInGameGuiManagerMP1::TryCompleteStateTransition(CArchitectureQueue& queue) {
  if (mPauseScreen.get() != nullptr && mNextState != NInGameGuiStatesMP1::kIGGS_PauseGame &&
      mNextState != NInGameGuiStatesMP1::kIGGS_PauseLogBook) {
    if (mPauseScreen->GetIsInTransition()) {
      return;
    }
    if (mPauseScreen->GetSwitchedToPointer()) {
      mPointerMessage = kPM_Show;
    }
    mPauseScreen.reset(nullptr);
  }
  if (mNextState <= NInGameGuiStatesMP1::kIGGS_InGame) {
    mMessageScreen.reset(nullptr);
    mSamusHud->ApplyHudOptions();
  }
  mPrevState = mNextState;
}

void CInGameGuiManagerMP1::ApplyHudOptions() { mSamusHud->ApplyHudOptions(); }

void CInGameGuiManagerMP1::ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input,
                                                  CArchitectureQueue& queue) {
  if (input.GetControllerIndex() != 0) {
    return;
  }
  if (mPointerMessage == kPM_Shown) {
    if (mgr.GetCommandFrame().GetDigitalHeldInput(
            NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_PointerIsMoved), input,
            CCommandFrame::kFM_Unfiltered)) {
      mPointerHeldTime = 0.f;
    } else {
      mPointerHeldTime = input.GetDeltaTime() + mPointerHeldTime;
      if (mPointerHeldTime >= 0.5f) {
        mMessageScreen->Exit();
        mPointerMessage = kPM_Accepted;
      }
    }
  }

  if (mPrevState <= NInGameGuiStatesMP1::kIGGS_InGame) {
    if (mNextState <= NInGameGuiStatesMP1::kIGGS_InGame) {
      mSamusHud->ProcessControllerInput(mgr, input);
    }
    return;
  }
  if (mPrevState > NInGameGuiStatesMP1::kIGGS_PauseHUDMessage || mNextState < NInGameGuiStatesMP1::kIGGS_MapScreen ||
      mNextState > NInGameGuiStatesMP1::kIGGS_PauseHUDMessage) {
    return;
  }
  switch (mPrevState) {
  case NInGameGuiStatesMP1::kIGGS_PauseHUDMessage:
    mMessageScreen->ProcessControllerInput(mgr);
    break;
  case NInGameGuiStatesMP1::kIGGS_PauseSaveGame:
    mSaveUI->ProcessControllerInput(mgr, input);
    break;
  case NInGameGuiStatesMP1::kIGGS_MapScreen:
    if (mAutoMapper->IsFullyInState(NGuiMapFormat::kS_Universe) ||
        mAutoMapper->IsFullyInState(NGuiMapFormat::kS_WorldMap)) {
      mAutoMapper->ProcessControllerInput(mgr, input);
      if (mAutoMapper->WantsToLeaveMapScreen(mgr)) {
        BeginStateTransition(NInGameGuiStatesMP1::kIGGS_InGame, mgr);
      }
    }
    break;
  default:
    if (mPauseScreen.get() != nullptr) {
      mPauseScreen->ProcessControllerInput(mgr, input);
    }
    break;
  }
}

void CInGameGuiManagerMP1::PauseGame(CStateManager& mgr, EInGameGuiState state) {
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue = skPauseLights[state - NInGameGuiStatesMP1::kIGGS_MapScreen];
  mgr.EmitUIProxyEvent(event);
  BeginStateTransition(state, mgr);
}

void CInGameGuiManagerMP1::UnpauseGame(CStateManager& mgr) {
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue = skInGameLights;
  mgr.EmitUIProxyEvent(event);
}

void CInGameGuiManagerMP1::ShowPauseGameHudMessage(CStateManager& mgr, uint message, float time, bool largeText,
                                                   const CObjectId& sound) {
  mHudMessage = message;
  mHudMessageTime = time;
  mHudMessageLargeText = largeText;
  mHudMessageSound = sound;
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue =
      skPauseLights[NInGameGuiStatesMP1::kIGGS_PauseHUDMessage - NInGameGuiStatesMP1::kIGGS_MapScreen];
  mgr.EmitUIProxyEvent(event);
  BeginStateTransition(NInGameGuiStatesMP1::kIGGS_PauseHUDMessage, mgr);
}

bool CInGameGuiManagerMP1::GetIsGameDraw() const { return mPauseScreenBackground->IsGameDraw(); }

void CInGameGuiManagerMP1::DoBeginStateTransition(const CStateManager& mgr) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  mAutoMapper->OnNewInGameGuiState(mNextState, mgr);
  if ((mNextState == NInGameGuiStatesMP1::kIGGS_PauseGame || mNextState == NInGameGuiStatesMP1::kIGGS_PauseLogBook) &&
      mPauseScreen.get() == nullptr) {
    int suit = 0;
    switch (logic.GetPlayerState()->GetCurrentSuitRaw()) {
    case CPlayerStateMP1::kPS_Phazon:
      suit = 3;
      break;
    case CPlayerStateMP1::kPS_Gravity:
      suit = 2;
      break;
    case CPlayerStateMP1::kPS_Varia:
      suit = 1;
      break;
    default:
      break;
    }
    mPauseScreen.reset(NEW CPauseScreenManagerMP1(mNextState == NInGameGuiStatesMP1::kIGGS_PauseLogBook
                                                      ? CPauseScreenManagerMP1::kPS_LogBook
                                                      : CPauseScreenManagerMP1::kPS_Inventory,
                                                  *mDependencyGroups[suit].GetT(), *mDependencyGroups[suit].GetT()));
  }
  if (mNextState >= NInGameGuiStatesMP1::kIGGS_MapScreen && mNextState <= NInGameGuiStatesMP1::kIGGS_PauseHUDMessage) {
    for (CToken& token : mPauseResources) {
      token.Lock();
    }
  } else {
    for (CToken& token : mPauseResources) {
      token.Unlock();
    }
  }
}
