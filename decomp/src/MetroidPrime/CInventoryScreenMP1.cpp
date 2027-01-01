#include "MetroidPrime/CInventoryScreenMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiModel.hpp"
#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiTextProperties.hpp"
#include "GuiSys/CGuiTextSupport.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/NCompileTimeCRC32.hpp"
#include "Kyoto/Text/CMessageTableManager.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CSamusDollMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NInputConverterMP1.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"

#define TEXT_ID(name) "[500EC6A0]_" name

namespace {

struct SInventoryItem {
  CInventoryScreenMP1::EItem mItem;
  const char* mName;
  const char* mDescription;
};

struct SInventoryCategory {
  int mCount;
  const SInventoryItem* mItems;
};

const int skMaxItems = 5;
const int skNoItem = 0x7fffffff;
const CColor4f skWhite(1.f, 1.f, 1.f, 1.f);
const CColor4f skHelpTextColor(1.f, 0.4f, 0.f, 1.f);

const SInventoryItem skBeams[] = {
    {CInventoryScreenMP1::kI_PowerBeam, TEXT_ID("PowerBeam"), TEXT_ID("PowerBeamDescription")},
    {CInventoryScreenMP1::kI_IceBeam, TEXT_ID("IceBeam"), TEXT_ID("IceBeamDescription")},
    {CInventoryScreenMP1::kI_WaveBeam, TEXT_ID("WaveBeam"), TEXT_ID("WaveBeamDescription")},
    {CInventoryScreenMP1::kI_PlasmaBeam, TEXT_ID("PlasmaBeam"), TEXT_ID("PlasmaBeamDescription")},
    {CInventoryScreenMP1::kI_PhazonBeam, TEXT_ID("PhazonBeam"), TEXT_ID("PhazonBeamDescription")},
};
const SInventoryItem skMorphBallItems[] = {
    {CInventoryScreenMP1::kI_MorphBall, TEXT_ID("MorphBall"), TEXT_ID("MorphBallDescription")},
    {CInventoryScreenMP1::kI_BoostBall, TEXT_ID("BoostBall"), TEXT_ID("BoostBallDescription")},
    {CInventoryScreenMP1::kI_SpiderBall, TEXT_ID("SpiderBall"), TEXT_ID("SpiderBallDescription")},
    {CInventoryScreenMP1::kI_Bomb, TEXT_ID("Bomb"), TEXT_ID("BombDescription")},
    {CInventoryScreenMP1::kI_PowerBomb, TEXT_ID("PowerBomb"), TEXT_ID("PowerBombDescription")},
};
const SInventoryItem skSuits[] = {
    {CInventoryScreenMP1::kI_PowerSuit, TEXT_ID("PowerSuit"), TEXT_ID("PowerSuitDescription")},
    {CInventoryScreenMP1::kI_VariaSuit, TEXT_ID("VariaSuit"), TEXT_ID("VariaSuitDescription")},
    {CInventoryScreenMP1::kI_GravitySuit, TEXT_ID("GravitySuit"),
     TEXT_ID("GravitySuitDescription")},
    {CInventoryScreenMP1::kI_PhazonSuit, TEXT_ID("PhazonSuit"), TEXT_ID("PhazonSuitDescription")},
    {CInventoryScreenMP1::kI_EnergyTank, TEXT_ID("EnergyTank"), TEXT_ID("EnergyTankDescription")},
};
const SInventoryItem skVisors[] = {
    {CInventoryScreenMP1::kI_CombatVisor, TEXT_ID("CombatVisor"),
     TEXT_ID("CombatVisorDescription")},
    {CInventoryScreenMP1::kI_ScanVisor, TEXT_ID("ScanVisor"), TEXT_ID("ScanVisorDescription")},
    {CInventoryScreenMP1::kI_XRayVisor, TEXT_ID("XRayVisor"), TEXT_ID("XRayVisorDescription")},
    {CInventoryScreenMP1::kI_ThermalVisor, TEXT_ID("ThermalVisor"),
     TEXT_ID("ThermoVisorDescription")},
};
const SInventoryItem skSecondaryItems[] = {
    {CInventoryScreenMP1::kI_SpaceJumpBoots, TEXT_ID("SpaceJumpBoots"),
     TEXT_ID("SpaceJumpBootsDescription")},
    {CInventoryScreenMP1::kI_GrappleBeam, TEXT_ID("GrappleBeam"),
     TEXT_ID("GrappleBeamDescription")},
    {CInventoryScreenMP1::kI_MissileLauncher, TEXT_ID("MissileLauncher"),
     TEXT_ID("MissileLauncherDescription")},
    {CInventoryScreenMP1::kI_ChargeBeam, TEXT_ID("ChargeBeam"), TEXT_ID("ChargeBeamDescription")},
    {CInventoryScreenMP1::kI_BeamCombo, TEXT_ID("BeamCombo"), TEXT_ID("BeamComboDescription")},
};

const SInventoryCategory skCategories[] = {
    {5, skBeams},
    {5, skMorphBallItems},
    {5, skSuits},
    {4, skVisors},
    {5, skSecondaryItems},
};

const char* const skCategoryNames[] = {
    TEXT_ID("BeamCategory"),   TEXT_ID("MorphBallCategory"),      TEXT_ID("SuitsCategory"),
    TEXT_ID("VisorsCategory"), TEXT_ID("SecondaryItemsCategory"),
};

const char* const skRotationIcons[] = {
    "LeftStick_Idle", "LeftStick_Up",        "LeftStick_UpLeft", "LeftStick_Left", "LeftStick_DownLeft",
    "LeftStick_Down", "LeftStick_DownRight", "LeftStick_Right",  "LeftStick_UpRight"};
const char* const skZoomOutIcons[] = {"ZoomOut_Idle", "ZoomOut_Pressed"};
const char* const skZoomInIcons[] = {"ZoomIn_Idle", "ZoomIn_Pressed"};
const char* const skPanIcons[] = {
    "RightStick_Idle", "RightStick_Up",        "RightStick_UpLeft", "RightStick_Left", "RightStick_DownLeft",
    "RightStick_Down", "RightStick_DownRight", "RightStick_Right",  "RightStick_UpRight"};

typedef rstl::reserved_vector< CMessageTableManager::STextParam, 5 > TTextParams;

inline void add_text(TTextParams& params, const rstl::u16string& text) {
  CMessageTableManager::STextParam param;
  param.mText = text;
  params.push_back(param);
}

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

inline bool is_pressed(const CStateManager& mgr, const CFinalInput& input,
                       NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

inline float get_analog(const CStateManager& mgr, const CFinalInput& input,
                        NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command),
                                              input, CCommandFrame::kFM_Filtered);
}

inline CColor4f with_alpha(const CColor4f& color, float alpha) {
  return CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), alpha);
}

} // namespace

CInventoryScreenMP1::CInventoryScreenMP1(const CPauseScreenManagerMP1* manager,
                                         const CStateManager& mgr,
                                         const CPlayerStateMP1& playerState, CGuiFrame& frame,
                                         const CDependencyGroup& suits,
                                         const CDependencyGroup& ballSuits)
: CPauseScreenMP1(manager, mgr, frame)
, mSamusDoll(NEW CSamusDollMP1(
      mgr, suits, ballSuits,
      CPlayerStateMP1::EPlayerSuit(playerState.GetCurrentSuitRaw() +
                                   (playerState.IsRenderFusionSuit() ? 4 : 0)),
      playerState.GetCurrentBeam(), playerState.HasPowerUp(CPlayerStateMP1::kIT_SpiderBall),
      playerState.HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam)))
, x318_(0.f)
, mTextBodyAlpha(0.f)
, mRotationIcon(0)
, mPanIcon(0)
, mZoomOutIcon(0)
, mZoomInIcon(0)
, mTextLeaveRequested(false)
, mTextViewing(false) {
  mModelHelpText = rstl::single_ptr< CGuiTextSupport >(NEW CGuiTextSupport(CGuiTextProperties(
      rstl::string_l("FONT_Deface"), false, true, NGuiUtils::kJH_Center, NGuiUtils::kJV_Bottom,
      1.f, skHelpTextColor, gpTweakGui->GetCompletionTitleOutlineColor(), skWhite,
      gpTweakGui->GetCompletionTitleOutlineSize(),
      CVector2i(COsContext::GetScreenWidth(), COsContext::GetScreenHeight()),
      CVector2i(COsContext::GetScreenWidth(), COsContext::GetScreenHeight()), CVector2i::skZeroVector, true)));
  mModelHelpText->SetNoDepthTest(true);
  UpdateModelHelpText();
}

void CInventoryScreenMP1::UpdateModelHelpText() {
  mModelHelpText->CheckAndRebuildTextSceneNode(
      *gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
      mStateManager.SceneManager()->GetMasterScene(),
      NControlMapper::GetCommandImageVector(mStateManager.GetFinalInput()));
  TTextParams params;
  add_text(params, CStringTableMPT::GetString(skRotationIcons[mRotationIcon]));
  add_text(params, CStringTableMPT::GetString(skZoomOutIcons[mZoomOutIcon]));
  add_text(params, CStringTableMPT::GetString(skZoomInIcons[mZoomInIcon]));
  add_text(params, CStringTableMPT::GetString(skPanIcons[mPanIcon]));
  rstl::u16string text;
  CStringTableMPT::GetString("ModelInstructions", params, text);
  mModelHelpText->SetText(text, "ModelInstructions", false, CGuiTextSupport::kFR_No);
}

CInventoryScreenMP1::~CInventoryScreenMP1() {
  for (int i = 0; i < skMaxItems; ++i) {
    mTextPaneTitles[i]->TextSupport().SetFontColor(skWhite);
    mModelRightTitleDecos[i]->SetColor(skWhite);
    mModelTitles[i]->SetColor(skWhite);
  }
  mModelRightHighlight->SetColor(skWhite);
  mModelHelpText->ReleaseSceneNodeProxies();
}

void CInventoryScreenMP1::BeginTransitionOut() { mTransitionState = kTS_Changing; }

bool CInventoryScreenMP1::IsStateTransitioning() const {
  return __builtin_fabsf(mSamusDoll->GetViewInterpolation()) > 0.f || mTransitionState == kTS_Changing;
}

void CInventoryScreenMP1::Touch() {
  mSamusDoll->Touch(mStateManager, mStateManager.SceneManager()->GetMasterScene());
}

void CInventoryScreenMP1::Update(CRandom16& random, float dt, CArchitectureQueue& queue) {
  CPauseScreenMP1::Update(random, dt, queue);
  if (__builtin_fabsf(mLightingChangeCooldown) < 1e-05f) {
    mSamusDoll->Update(mStateManager, random, dt);
  }

  if (mFocusMenu == kFM_TextScroll) {
    if (mTextViewing) {
      mTextBodyAlpha = CMath::NeonMin(dt * 4.f + mTextBodyAlpha, 1.f);
    } else {
      mTextBodyAlpha = CMath::NeonMax(mTextBodyAlpha - dt * 4.f, 0.f);
    }
    mTextPaneBody->SetColor(CColor4f(1.f, 1.f, 1.f, mTextBodyAlpha));
    const CColor4f otherColor(1.f, 1.f, 1.f, 1.f - mTextBodyAlpha);
    mBaseWidgetYIcon->SetColor(otherColor);
    mTextPanePercent->SetColor(otherColor);
    if (mTextBodyAlpha == 0.f && mTransitionState == kTS_In) {
      SetFocusMenu(kFM_RightMenu);
    }
  } else {
    const float alpha = 1.f - GetOutOfHelmetFactor();
    mBaseWidgetYIcon->SetColor(with_alpha(mBaseWidgetYIcon->GetColor(), alpha));
    mTextPanePercent->SetColor(with_alpha(mTextPanePercent->GetColor(), alpha));
  }

  mSamusDoll->StartTransitionToBallMode(
      mTableGroupLeftLog->GetUserSelection() == kIC_MorphBall && mFocusMenu != kFM_LeftMenu);
  UpdateDollEquipment();
  if (mTransitionState == kTS_Changing && mTextBodyAlpha == 0.f) {
    mTransitionState = kTS_Out;
  }
  UpdateModelHelpText();
}

void CInventoryScreenMP1::UpdateDollEquipment() {
  bool pulseSuit = false;
  bool pulseBeam = false;
  bool pulseGrapple = false;
  bool pulseBoots = false;
  bool pulseVisor = false;
  if (mFocusMenu == kFM_RightMenu) {
    switch (mTableGroupLeftLog->GetUserSelection()) {
    case kIC_Beam:
      pulseBeam = true;
      break;
    case kIC_Suits:
      pulseSuit = true;
      break;
    case kIC_Visors:
      pulseVisor = true;
      break;
    case kIC_SecondaryItems:
      pulseGrapple = skSecondaryItems[mRightSelection].mItem == kI_GrappleBeam;
      pulseBoots = skSecondaryItems[mRightSelection].mItem == kI_SpaceJumpBoots;
      pulseBeam = skSecondaryItems[mRightSelection].mItem == kI_MissileLauncher;
      break;
    default:
      break;
    }
  }
  mSamusDoll->SetPulseSuit(pulseSuit);
  mSamusDoll->SetPulseBeam(pulseBeam);
  mSamusDoll->SetPulseGrapple(pulseGrapple);
  mSamusDoll->SetPulseBoots(pulseBoots);
  mSamusDoll->SetPulseVisor(pulseVisor);
}

void CInventoryScreenMP1::ProcessControllerInput(const CFinalInput& input) {
  if (mTransitionState == kTS_Out || mSamusDoll->IsViewInterpolating()) {
    return;
  }
  const float view = __builtin_fabsf(mSamusDoll->GetViewInterpolation());
  const bool accept = is_pressed(mStateManager, input, NControlCommands::kC_MenuAccept);
  const bool cancel = is_pressed(mStateManager, input, NControlCommands::kC_MenuCancel);
  const bool trophy = is_pressed(mStateManager, input, NControlCommands::ECommand(0x7d));

  if (trophy && mSamusDoll->IsReady() && (view > 0.f || mFocusMenu != kFM_TextScroll)) {
    mSamusDoll->SetTrophyModeEnabled(view == 0.f);
  }
  if (view == 1.f) {
    if (accept) {
      mSamusDoll->SetTrophyModeEnabled(false);
      mExitPauseScreen = true;
    } else if (cancel) {
      mSamusDoll->SetTrophyModeEnabled(false);
    }
  }

  if (view > 0.f) {
    const float motion = input.GetDeltaTime() * 6.f;
    const float circleUp = get_analog(mStateManager, input, NControlCommands::ECommand(0x73));
    const float circleDown = get_analog(mStateManager, input, NControlCommands::ECommand(0x74));
    const float circleLeft = get_analog(mStateManager, input, NControlCommands::ECommand(0x75));
    const float circleRight = get_analog(mStateManager, input, NControlCommands::ECommand(0x76));
    const float moveUp = get_analog(mStateManager, input, NControlCommands::ECommand(0x77));
    const float moveDown = get_analog(mStateManager, input, NControlCommands::ECommand(0x78));
    const float moveLeft = get_analog(mStateManager, input, NControlCommands::ECommand(0x79));
    const float moveRight = get_analog(mStateManager, input, NControlCommands::ECommand(0x7a));
    const float zoomIn = get_analog(mStateManager, input, NControlCommands::ECommand(0x7b));
    const float zoomOut = get_analog(mStateManager, input, NControlCommands::ECommand(0x7c));

    const NMapUtilsMP1::EZoomState zoom = NMapUtilsMP1::get_zoom_state(mStateManager);
    mZoomOutIcon = zoom == NMapUtilsMP1::kZS_Out || zoom == NMapUtilsMP1::kZS_Both;
    mZoomInIcon = zoom == NMapUtilsMP1::kZS_In || zoom == NMapUtilsMP1::kZS_Both;
    mRotationIcon = NMapUtilsMP1::get_stick_icon(circleUp, circleDown, circleLeft, circleRight);
    mPanIcon = NMapUtilsMP1::get_stick_icon(moveUp, moveDown, moveLeft, moveRight);

    mSamusDoll->TranslateCamera(CVector3f(motion * 0.25f * (moveLeft - moveRight),
                                          motion * 0.25f * (moveDown - moveUp),
                                          (zoomIn - zoomOut) * motion * -0.5f),
                                input.GetDeltaTime());
    mSamusDoll->RotateCamera(motion * 0.5f * (circleDown - circleUp),
                             motion * 0.5f * (circleLeft - circleRight), input.GetDeltaTime());
    return;
  }

  mTextViewing = false;
  if (mFocusMenu == kFM_TextScroll) {
    const int oldPage = mTextPaneBody->GetTextSupport().GetScrollPageIndex();
    const int pageCount = mTextPaneBody->TextSupport().GetNumScrollPages();
    const bool lastPage = oldPage == pageCount - 1;
    const bool up = is_pressed(mStateManager, input, NControlCommands::ECommand(0x6c));
    const bool down = is_pressed(mStateManager, input, NControlCommands::ECommand(0x6d));
    if (pageCount != -1) {
      int newPage = oldPage;
      if (up) {
        newPage = rstl::max_val(oldPage - 1, 0);
      } else if (down || (accept && !lastPage)) {
        newPage = rstl::min_val(oldPage + 1, pageCount - 1);
      }
      mTextPaneBody->TextSupport().SetScrollPageIndex(newPage);
      if (oldPage != newPage) {
        play_sound(NMP1AudioSounds::SFXui_x_invscrol_00_oneshot);
      }
      mPulseTextArrowTop = newPage > 0;
      mPulseTextArrowBottom = !lastPage;
    } else {
      mPulseTextArrowTop = false;
      mPulseTextArrowBottom = false;
    }
    if (!mTextLeaveRequested) {
      mTextLeaveRequested = cancel || (accept && lastPage);
      mTextViewing = !mTextLeaveRequested;
    } else {
      mTextViewing = false;
    }
  } else {
    mPulseTextArrowTop = false;
    mPulseTextArrowBottom = false;
  }

  if (mTransitionState != kTS_In) {
    mTextViewing = false;
  }
  CPauseScreenMP1::ProcessControllerInput(input);
}

void CInventoryScreenMP1::PreRender() {
  CPauseScreenMP1::PreRender();
  mSamusDoll->PreRender(mStateManager);
}

void CInventoryScreenMP1::Draw(CGuiRenderCommandState& state, CGameRenderCommandState& gameState,
                               float transition, float frameAlpha, float outOfHelmet) const {
  CPauseScreenMP1::Draw(state, gameState, transition, frameAlpha, outOfHelmet);
  if (mReady) {
    mSamusDoll->Draw(state, gameState, mStateManager, (1.f - mTextBodyAlpha) * transition);
  }
  if (outOfHelmet > 0.f && transition > 0.f && mModelHelpText.get() != nullptr) {
    mModelHelpText->SetGeometryColor(CColor4f(1.f, 1.f, 1.f, transition * outOfHelmet));
    const float width = static_cast< float >(COsContext::GetScreenWidth());
    const float height = static_cast< float >(COsContext::GetScreenHeight());
    const CTransform4f xf = CTransform4f::Translate(
        CVector3f(width * -0.5f, height * 1.05f + height * -0.5f, -0.f));
    const CAABox box(CVector3f(0.f, 0.f, -1.f), CVector3f(width, height, 1.f));
    mModelHelpText->HUDRenderOrtho(state, box, xf, skWhite, SDepthModeState(kDM_Always),
                                   SBlendModeState(EBlendMode(2)));
  }
}

float CInventoryScreenMP1::GetOutOfHelmetFactor() const {
  return __builtin_fabsf(mSamusDoll->GetViewInterpolation());
}

bool CInventoryScreenMP1::TryFinishLoad() { return true; }

void CInventoryScreenMP1::InitializeFrameScreenSpecific(CStateManager& mgr) {
  for (int i = 0; i < kIC_Count; ++i) {
    CGuiTextPane* const pane = mTextPaneCategories[i];
    if (CategoryEnabled(EItemCategory(i))) {
      pane->TextSupport().SetTextByStringId(skCategoryNames[i], false, CGuiTextSupport::kFR_No);
    } else {
      pane->TextSupport().SetTextByStringId(TEXT_ID("QuestionMarks"), false,
                                            CGuiTextSupport::kFR_No);
      mTableGroupLeftLog->GetWorkerWidget(i)->SetIsEnabled(false);
    }
  }
  mTextPaneTitle->TextSupport().SetTextByStringId(TEXT_ID("InventoryScreenTitle"), false,
                                                  CGuiTextSupport::kFR_No);
  mBaseWidgetYIcon->SetVisibility(true, NGuiUtils::kTM_Children);
  mBaseWidgetYIcon->SetColor(skWhite);
  mTextPaneYText->TextSupport().SetTextByStringId(TEXT_ID("TrophyMode"), false,
                                                  CGuiTextSupport::kFR_No);

  const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
  // The names are guesses: which lights the room of the pause screen has.
  static const CDataEnumValue skInventoryLights(
      NCOMPILE_TIME_CRC32::crc32guid("75f8f1b4-d011-4e02-9c18-4d58a81de1e0"));
  static const CDataEnumValue skInventoryPhazonLights(
      NCOMPILE_TIME_CRC32::crc32guid("c3ebe6b0-dc96-4132-80cc-aec4f5cb18c3"));
  NUIRelayGOC::SUIProxyEventData event;
  event.mEvent = NUIRelayGOC::EUIProxyEvent(13);
  event.mFilter.mValue = playerState->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit)
                             ? skInventoryPhazonLights
                             : skInventoryLights;
  mgr.EmitUIProxyEvent(event);
  StartLightingChangeCooldown();
}

bool CInventoryScreenMP1::CategoryEnabled(EItemCategory category) const {
  const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
  switch (category) {
  case kIC_Beam:
  case kIC_Suits:
  case kIC_Visors:
    return true;
  case kIC_MorphBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_MorphBall);
  case kIC_SecondaryItems:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SpaceJumpBoots) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Missiles) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_ChargeBeam) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_SuperMissile) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_IceSpreader) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Wavebuster) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Flamethrower);
  default:
    return false;
  }
}

void CInventoryScreenMP1::OnFocusMenuChanged(EFocusMenu old) {
  if (mFocusMenu == kFM_LeftMenu) {
    const int first = FindFirstValidRightMenuItem();
    mRightSelection = first;
    RightMenuSelectionChanged(first, first);
  } else if (mFocusMenu == kFM_TextScroll) {
    mTextViewing = true;
    InitializeItemDescriptionView();
  }
}

void CInventoryScreenMP1::InitializeItemDescriptionView() {
  mTextLeaveRequested = false;
  const SInventoryItem& item =
      skCategories[mTableGroupLeftLog->GetUserSelection()].mItems[mRightSelection];
  rstl::u16string text = CStringTableMPT::GetString(item.mDescription);
  if (item.mItem == kI_BeamCombo) {
    const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
    text += CStringTableMPT::GetString(playerState->HasPowerUp(CPlayerStateMP1::kIT_SuperMissile)
                                           ? TEXT_ID("PowerBeamComboDescription")
                                           : TEXT_ID("EmptyBeamComboDescription"));
    text += CStringTableMPT::GetString(playerState->HasPowerUp(CPlayerStateMP1::kIT_IceSpreader)
                                           ? TEXT_ID("IceBeamComboDescription")
                                           : TEXT_ID("EmptyBeamComboDescription"));
    text += CStringTableMPT::GetString(playerState->HasPowerUp(CPlayerStateMP1::kIT_Wavebuster)
                                           ? TEXT_ID("WaveBeamComboDescription")
                                           : TEXT_ID("EmptyBeamComboDescription"));
    text += CStringTableMPT::GetString(playerState->HasPowerUp(CPlayerStateMP1::kIT_Flamethrower)
                                           ? TEXT_ID("PlasmaBeamComboDescription")
                                           : TEXT_ID("EmptyBeamComboDescription"));
  }
  mTextPaneBody->TextSupport().SetText(text, item.mDescription, true, CGuiTextSupport::kFR_No);
  mTextPaneBody->TextSupport().SetScrollPageIndex(0);
}

int CInventoryScreenMP1::FindFirstValidRightMenuItem() const {
  const SInventoryCategory& category = skCategories[mTableGroupLeftLog->GetUserSelection()];
  int first = skNoItem;
  for (int i = 0; i < category.mCount; ++i) {
    if (ItemEnabled(category.mItems[i].mItem) && i < first) {
      first = i;
    }
  }
  return first;
}

void CInventoryScreenMP1::InitializeRightMenu() {
  CPauseScreenMP1::InitializeRightMenu();
  const SInventoryCategory& category = skCategories[mTableGroupLeftLog->GetUserSelection()];
  int first = skNoItem;
  for (int i = 0; i < skMaxItems; ++i) {
    CGuiTextPane* const pane = mTextPaneTitles[i];
    if (i < category.mCount) {
      const SInventoryItem& item = category.mItems[i];
      if (ItemEnabled(item.mItem)) {
        pane->TextSupport().SetTextByStringId(item.mName, false, CGuiTextSupport::kFR_No);
        mTableGroupRightLog->GetWorkerWidget(i + 1)->SetIsEnabled(true);
        if (i < first) {
          first = i;
        }
      } else {
        pane->TextSupport().SetTextByStringId(TEXT_ID("QuestionMarks"), false,
                                              CGuiTextSupport::kFR_No);
        mTableGroupRightLog->GetWorkerWidget(i + 1)->SetIsEnabled(false);
      }
    } else {
      pane->TextSupport().SetText(rstl::u16string_l(u""), nullptr, false, CGuiTextSupport::kFR_No);
      mTableGroupRightLog->GetWorkerWidget(i + 1)->SetIsEnabled(false);
    }
  }
  if (first != skNoItem) {
    mRightSelection = first;
    RightMenuSelectionChanged(first, first);
  }
  mTableGroupRightLog->GetWorkerWidget(0)->SetIsEnabled(false);
  mTableGroupRightLog->GetWorkerWidget(mTableGroupRightLog->GetElementCount() - 1)
      ->SetIsEnabled(false);
  OverrideFrameColors(false, gpTweakGuiColors->GetPauseItemAmberColor(),
                      gpTweakGuiColors->GetPauseItemBlueColor());
}

bool CInventoryScreenMP1::ItemEnabled(EItem item) const {
  const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
  switch (item) {
  case kI_PowerBeam:
  case kI_PowerSuit:
  case kI_CombatVisor:
    return true;
  case kI_IceBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_IceBeam);
  case kI_WaveBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_WaveBeam);
  case kI_PlasmaBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_PlasmaBeam);
  case kI_PhazonBeam:
  case kI_PhazonSuit:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_PhazonSuit);
  case kI_MorphBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_MorphBall);
  case kI_BoostBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_BoostBall);
  case kI_SpiderBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SpiderBall);
  case kI_Bomb:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs);
  case kI_PowerBomb:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_PowerBombs);
  case kI_VariaSuit:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_VariaSuit);
  case kI_GravitySuit:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_GravitySuit);
  case kI_EnergyTank:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_EnergyTanks);
  case kI_ScanVisor:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_ScanVisor);
  case kI_XRayVisor:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_XRayVisor);
  case kI_ThermalVisor:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_ThermalVisor);
  case kI_SpaceJumpBoots:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SpaceJumpBoots);
  case kI_GrappleBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam);
  case kI_MissileLauncher:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_Missiles);
  case kI_ChargeBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_ChargeBeam);
  case kI_BeamCombo:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SuperMissile) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_IceSpreader) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Wavebuster) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Flamethrower);
  default:
    return false;
  }
}

int CInventoryScreenMP1::GetNumRightMenuItems() const {
  return skCategories[mTableGroupLeftLog->GetUserSelection()].mCount;
}

bool CInventoryScreenMP1::CanLeftMenuAdvance() const { return mSamusDoll->IsReady(); }

bool CInventoryScreenMP1::CanRightMenuAdvance() const {
  return __builtin_fabsf(mSamusDoll->GetViewInterpolation()) == 0.f;
}

void CInventoryScreenMP1::RightMenuSelectionChangedScreenSpecific(int oldSelection,
                                                                  int newSelection) {}

void CInventoryScreenMP1::OverrideFrameColors(bool active, const CColor4f& frameColor,
                                              const CColor4f& textColor) {
  mBaseWidgetRightLog->SetColor(active ? CColor4f(1.f, 1.f, 1.f, 1.f)
                                       : CColor4f(1.f, 1.f, 1.f, 0.712291f));
  const SInventoryCategory& category = skCategories[mTableGroupLeftLog->GetUserSelection()];
  for (int i = 0; i < skMaxItems; ++i) {
    CGuiTextPane* const pane = mTextPaneTitles[i];
    const bool equipped = i < category.mCount && ItemEquipped(category.mItems[i].mItem);
    mModelRightTitleDecos[i]->SetColor(equipped ? gpTweakGuiColors->GetPauseItemEquippedColor()
                                                : frameColor);
    pane->TextSupport().SetFontColor(equipped ? gpTweakGuiColors->GetPauseItemEquippedColor()
                                              : textColor);
  }
}

bool CInventoryScreenMP1::ItemEquipped(EItem item) const {
  const CPlayerStateMP1* const playerState = GameLogicMP1(mStateManager).GetPlayerState();
  switch (item) {
  case kI_PowerBeam:
    return playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Power;
  case kI_IceBeam:
    return playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Ice;
  case kI_WaveBeam:
    return playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Wave;
  case kI_PlasmaBeam:
    return playerState->GetCurrentBeam() == CPlayerStateMP1::kBI_Plasma;
  case kI_PhazonBeam:
    // An item's number, as in the GameCube game: never so.
    return static_cast< int >(playerState->GetCurrentBeam()) == CPlayerStateMP1::kIT_UnknownItem2;
  case kI_MorphBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_MorphBall);
  case kI_BoostBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_BoostBall);
  case kI_SpiderBall:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SpiderBall);
  case kI_Bomb:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_MorphBallBombs);
  case kI_PowerBomb:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_PowerBombs);
  case kI_PowerSuit:
    return playerState->GetCurrentSuitRaw() == CPlayerStateMP1::kPS_Power;
  case kI_VariaSuit:
    return playerState->GetCurrentSuitRaw() == CPlayerStateMP1::kPS_Varia;
  case kI_GravitySuit:
    return playerState->GetCurrentSuitRaw() == CPlayerStateMP1::kPS_Gravity;
  case kI_PhazonSuit:
    return playerState->GetCurrentSuitRaw() == CPlayerStateMP1::kPS_Phazon;
  case kI_EnergyTank:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_EnergyTanks);
  case kI_CombatVisor:
    return playerState->GetCurrentVisor() == CPlayerStateMP1::kPV_Combat;
  case kI_ScanVisor:
    return playerState->GetCurrentVisor() == CPlayerStateMP1::kPV_Scan;
  case kI_XRayVisor:
    return playerState->GetCurrentVisor() == CPlayerStateMP1::kPV_XRay;
  case kI_ThermalVisor:
    return playerState->GetCurrentVisor() == CPlayerStateMP1::kPV_Thermal;
  case kI_SpaceJumpBoots:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SpaceJumpBoots);
  case kI_GrappleBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam);
  case kI_MissileLauncher:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_Missiles);
  case kI_ChargeBeam:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_ChargeBeam);
  case kI_BeamCombo:
    return playerState->HasPowerUp(CPlayerStateMP1::kIT_SuperMissile) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_IceSpreader) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Wavebuster) ||
           playerState->HasPowerUp(CPlayerStateMP1::kIT_Flamethrower);
  default:
    return false;
  }
}

void CInventoryScreenMP1::OverrideMenuHighlights(bool active, int selection,
                                                 const CColor4f& selected,
                                                 const CColor4f& unselected) {
  const CColor4f selectedColor =
      CColor4f::Modulate(gpTweakGuiColors->GetPauseItemAmberColor(), selected);
  const CColor4f unselectedColor =
      CColor4f::Modulate(gpTweakGuiColors->GetPauseItemAmberColor(), unselected);
  const SInventoryCategory& category = skCategories[mTableGroupLeftLog->GetUserSelection()];
  for (int i = 0; i < skMaxItems; ++i) {
    const bool equipped = i < category.mCount && ItemEquipped(category.mItems[i].mItem);
    if (active) {
      const bool isSelected = i == selection;
      if (isSelected && equipped) {
        mModelRightHighlight->SetColor(gpTweakGuiColors->GetPauseItemEquippedColor());
        mModelTitles[i]->SetColor(selectedColor);
      } else {
        mModelTitles[i]->SetColor(isSelected ? selectedColor : unselectedColor);
        if (isSelected) {
          mModelRightHighlight->SetColor(selectedColor);
        }
      }
    } else {
      mModelTitles[i]->SetColor(unselectedColor);
    }
  }
}

bool CInventoryScreenMP1::IsOverridingRightMenuColors() const { return true; }
