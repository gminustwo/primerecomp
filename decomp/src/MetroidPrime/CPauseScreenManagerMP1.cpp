#include "MetroidPrime/CPauseScreenManagerMP1.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Text/CStringTableMPT.hpp"
#include "MetroidPrime/CInventoryScreenMP1.hpp"
#include "MetroidPrime/CLogBookScreenMP1.hpp"
#include "MetroidPrime/COptionsScreenMP1.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"

namespace {

const char* const skInstructionLabels[] = {
    "[500EC6A0]_LogBookScreenInstructionPanelLabel",
    "[500EC6A0]_OptionsScreenInstructionPanelLabel",
    "[500EC6A0]_InventoryScreenInstructionPanelLabel",
    "Blank",
    "Blank",
};

inline void play_sound(const CObjectId& id) {
  NMP1AudioUtils::CSfxManager::SfxStart(id, 127, 64, true, 127, false, 0);
}

inline bool IsPressed(const CStateManager& mgr, const CFinalInput& input,
                      NControlCommands::ECommand command) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(
      NControlCommands::GetDataEnumValueForCommand(command), input, CCommandFrame::kFM_Filtered);
}

inline void SetText(CGuiTextPane* pane, const char* id) {
  pane->TextSupport().SetText(CStringTableMPT::GetString(id), nullptr, false,
                              CGuiTextSupport::kFR_No);
}

inline CPauseScreenManagerMP1::EPauseScreen
GetPreviousScreen(CPauseScreenManagerMP1::EPauseScreen screen) {
  switch (screen) {
  case CPauseScreenManagerMP1::kPS_LogBook:
    return CPauseScreenManagerMP1::kPS_Inventory;
  case CPauseScreenManagerMP1::kPS_Options:
    return CPauseScreenManagerMP1::kPS_LogBook;
  case CPauseScreenManagerMP1::kPS_Inventory:
    return CPauseScreenManagerMP1::kPS_Options;
  default:
    return CPauseScreenManagerMP1::kPS_Gameplay;
  }
}

inline CPauseScreenManagerMP1::EPauseScreen
GetNextScreen(CPauseScreenManagerMP1::EPauseScreen screen) {
  switch (screen) {
  case CPauseScreenManagerMP1::kPS_LogBook:
    return CPauseScreenManagerMP1::kPS_Options;
  case CPauseScreenManagerMP1::kPS_Options:
    return CPauseScreenManagerMP1::kPS_Inventory;
  case CPauseScreenManagerMP1::kPS_Inventory:
    return CPauseScreenManagerMP1::kPS_LogBook;
  default:
    return CPauseScreenManagerMP1::kPS_Gameplay;
  }
}

} // namespace

CPauseScreenManagerMP1::CPauseScreenManagerMP1(EPauseScreen screen, const CDependencyGroup& suits,
                                               const CDependencyGroup& ballSuits)
: mInitialScreen(screen)
, mRotateDirection(kRD_None)
, mCurrentScreen(kPS_Gameplay)
, mNextScreen(kPS_Gameplay)
, mTransitionTime(0.f)
, mSuits(suits)
, mBallSuits(ballSuits)
, mPauseScreen(gpResourceStore->GetObj("FRME_PauseScreen"))
, mLoadedPauseScreen(nullptr)
, mInstructions(gpResourceStore->GetObj("FRME_PauseScreenInstructions"))
, mLoadedInstructions(nullptr)
, mTextPaneL1(nullptr)
, mTextPaneR(nullptr)
, mTextPaneA(nullptr)
, mTextPaneB(nullptr)
, mTextPaneReturn(nullptr)
, mTextPaneNext(nullptr)
, mTextPaneBack(nullptr)
, mTextPaneNextText(nullptr)
, mTextPaneExitText(nullptr)
, mTextPaneBackText(nullptr)
, mFullyLoaded(false)
, mFadeWithScreen(true)
, mPointerAtStart(false)
, mSwitchedToPointer(false)
, mShowingSubScreenMenu(false) {
  mPauseScreen.Lock();
  mInstructions.Lock();
  play_sound(NMP1AudioSounds::SFXui_x_invon_00_oneshot);
}

CPauseScreenManagerMP1::~CPauseScreenManagerMP1() {
  if (mLoadedPauseScreen != nullptr) {
    mLoadedPauseScreen->ReleaseSceneNodeProxies();
  }
  if (mLoadedInstructions != nullptr) {
    mLoadedInstructions->ReleaseSceneNodeProxies();
  }
}

void CPauseScreenManagerMP1::Touch(const CStateManager& mgr) {
  const CObjectId id = CObjectId::Invalid();
  const rstl::ncrc_ptr< CSceneProxy >& scene = mgr.SceneManager()->GetMasterScene();
  const rstl::ncrc_ptr< rstl::vector< CObjectId > >& images =
      NControlMapper::GetCommandImageVector(mgr.GetFinalInput());
  if (mLoadedPauseScreen != nullptr) {
    mLoadedPauseScreen->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
  if (mLoadedInstructions != nullptr) {
    mLoadedInstructions->Touch(*gpResourceStore, *gpResourceFactory, id, scene, images);
  }
}

void CPauseScreenManagerMP1::Update(CStateManager& mgr, CRandom16& random, float dt,
                                    CArchitectureQueue& queue) {
  if (!TryFinishLoad(mgr)) {
    return;
  }
  if (mCurrentScreen != mNextScreen) {
    mTransitionTime = CMath::NeonMax(mTransitionTime - dt, 0.f);
    if ((mScreen.get() == nullptr || !mScreen->IsStateTransitioning()) && mTransitionTime == 0.f) {
      CompleteStateTransition(mgr);
    }
  }
  if (mScreen.get() == nullptr || !mScreen->CheckLoadComplete(mgr)) {
    return;
  }
  mScreen->Touch();
  mScreen->Update(random, dt, queue);
  const float limit = mCurrentScreen != mNextScreen ? mTransitionTime * 2.f : 1.f;
  const float alpha = mScreen->GetAlpha() < limit ? mScreen->GetAlpha() : limit;
  mTextPaneA->SetColor(CColor4f(1.f, 1.f, 1.f, alpha));
  mTextPaneB->SetColor(CColor4f(1.f, 1.f, 1.f, alpha));
  if (mShowingSubScreenMenu != mScreen->GetShowingSubScreenMenu()) {
    mShowingSubScreenMenu = mScreen->GetShowingSubScreenMenu();
    mTextPaneL1->SetIsVisible(!mShowingSubScreenMenu);
    mTextPaneR->SetIsVisible(!mShowingSubScreenMenu);
    mTextPaneA->SetIsVisible(!mShowingSubScreenMenu);
    mTextPaneB->SetIsVisible(!mShowingSubScreenMenu);
    mTextPaneReturn->SetIsVisible(!mShowingSubScreenMenu);
    mTextPaneExitText->SetIsVisible(!mShowingSubScreenMenu);
  }
}

bool CPauseScreenManagerMP1::TryFinishLoad(const CStateManager& mgr) {
  if (mFullyLoaded) {
    return true;
  }
  if (mLoadedInstructions == nullptr) {
    if (!mInstructions.TryToCache()) {
      return false;
    }
    mLoadedInstructions = mInstructions.GetLast();
    InitializeInstructionsFrame();
  }
  if (mLoadedPauseScreen == nullptr) {
    if (!mPauseScreen.TryToCache()) {
      return false;
    }
    mLoadedPauseScreen = mPauseScreen.GetLast();
  }
  if (mLoadedPauseScreen->GetSceneNodeProxy() == nullptr ||
      mLoadedInstructions->GetSceneNodeProxy() == nullptr) {
    return false;
  }
  mFullyLoaded = true;
  BeginTransitionTo(mgr, mInitialScreen, kRD_None, 1.1920929e-07f);
  mFadeWithScreen = true;
  mPointerAtStart = gpGameState->GetGameOptions().GetCurrentControllerScheme() == CGameOptionsMP1::kCS_Pointer;
  return true;
}

void CPauseScreenManagerMP1::CompleteStateTransition(const CStateManager& mgr) {
  mCurrentScreen = mNextScreen;
  if (mScreen->GetTransitionState() == CPauseScreenMP1::kTS_Out) {
    mScreen = rstl::auto_ptr< CPauseScreenMP1 >();
    mScreen = rstl::auto_ptr< CPauseScreenMP1 >(
        NewPauseScreen(mNextScreen, mgr, *mLoadedPauseScreen));
  }
  mTextPaneA->TextSupport().SetTextByStringId(
      skInstructionLabels[GetPreviousScreen(mCurrentScreen)], false, CGuiTextSupport::kFR_No);
  mTextPaneB->TextSupport().SetTextByStringId(skInstructionLabels[GetNextScreen(mCurrentScreen)],
                                              false, CGuiTextSupport::kFR_No);
}

bool CPauseScreenMP1::CheckLoadComplete(CStateManager& mgr) {
  if (!mReady) {
    mReady = TryFinishLoad();
    if (!mReady) {
      return false;
    }
    InitializeFrameScreenSpecific(mgr);
    SetFocusMenu(kFM_LeftMenu);
    UpdateMenuHighlights(mTableGroupLeftLog, CColor4f(1.f, 1.f, 1.f, 1.f),
                         CColor4f(1.f, 1.f, 1.f, 0.5f));
    InitializeRightMenu();
  }
  return true;
}

void CPauseScreenManagerMP1::ProcessControllerInput(const CStateManager& mgr,
                                                    const CFinalInput& input) {
  if (!mFullyLoaded || !IsPauseScreen(mCurrentScreen)) {
    return;
  }
  bool canGoBack = false;
  if (mScreen.get() != nullptr && mScreen->GetIsReady()) {
    canGoBack =
        mScreen->GetFocusMenu() == CPauseScreenMP1::kFM_LeftMenu && !mScreen->GetShowingQuitMenu();
    mScreen->ProcessControllerInput(input);
  }
  const bool next = IsPressed(mgr, input, NControlCommands::kC_MenuAccept);
  const bool back = IsPressed(mgr, input, NControlCommands::kC_MenuCancel);
  const bool exit = IsPressed(mgr, input, NControlCommands::kC_ExitPauseScreen);
  const bool shiftLeft = IsPressed(mgr, input, NControlCommands::kC_PreviousPauseScreen);
  const bool shiftRight = IsPressed(mgr, input, NControlCommands::kC_NextPauseScreen);

  if (CanBeginTransition()) {
    const bool wantsBack = canGoBack && back;
    if (wantsBack || exit || (mScreen.get() != nullptr && mScreen->WantsToEnterGameplay())) {
      play_sound(NMP1AudioSounds::SFXui_x_invoff_00_oneshot);
      BeginTransitionTo(mgr, kPS_Gameplay, kRD_None, 0.5f);
    } else if (shiftLeft) {
      const ERotateDirection direction = IsPauseScreen(mCurrentScreen) ? kRD_Left : kRD_None;
      play_sound(NMP1AudioSounds::SFXui_x_invflip_00_oneshot);
      BeginTransitionTo(mgr, GetPreviousScreen(mCurrentScreen), direction, 0.5f);
    } else if (shiftRight) {
      const ERotateDirection direction = IsPauseScreen(mCurrentScreen) ? kRD_Right : kRD_None;
      play_sound(NMP1AudioSounds::SFXui_x_invflip_00_oneshot);
      BeginTransitionTo(mgr, GetNextScreen(mCurrentScreen), direction, 0.5f);
    }
  }

  SetText(mTextPaneL1,
          shiftLeft ? "[500EC6A0]_ShiftLeftButtonPressed" : "[500EC6A0]_ShiftLeftButton");
  SetText(mTextPaneR,
          shiftRight ? "[500EC6A0]_ShiftRightButtonPressed" : "[500EC6A0]_ShiftRightButton");
  SetText(mTextPaneReturn, exit ? "[500EC6A0]_ExitButtonPressed" : "[500EC6A0]_ExitButton");
  SetText(mTextPaneNext, next ? "[500EC6A0]_NextButtonPressed" : "[500EC6A0]_NextButton");
  SetText(mTextPaneBack, back ? "[500EC6A0]_BackButtonPressed" : "[500EC6A0]_BackButton");
}

bool CPauseScreenManagerMP1::IsFullyLoaded() const { return mFullyLoaded; }

bool CPauseScreenManagerMP1::CanBeginTransition() const {
  return mCurrentScreen == mNextScreen &&
         (mScreen.get() == nullptr || !mScreen->IsStateTransitioning());
}

bool CPauseScreenMP1::WantsToEnterGameplay() const { return mExitPauseScreen; }

void CPauseScreenManagerMP1::BeginTransitionTo(const CStateManager& mgr, EPauseScreen screen,
                                               ERotateDirection direction, float time) {
  if (mNextScreen == screen) {
    return;
  }
  mNextScreen = screen;
  mRotateDirection = direction;
  mTransitionTime = time;
  if (mScreen.get() != nullptr) {
    mScreen->BeginTransitionOut();
  } else {
    mScreen =
        rstl::auto_ptr< CPauseScreenMP1 >(NewPauseScreen(screen, mgr, *mLoadedPauseScreen));
  }
  mFadeWithScreen = false;
  if (screen == kPS_Gameplay && !mPointerAtStart) {
    mSwitchedToPointer =
        gpGameState->GetGameOptions().GetCurrentControllerScheme() == CGameOptionsMP1::kCS_Pointer;
  }
}

void CPauseScreenManagerMP1::PreRender(const CStateManager& mgr) {
  if (mFullyLoaded && mScreen.get() != nullptr && mScreen->GetCanDraw()) {
    mScreen->PreRender();
  }
}

void CPauseScreenManagerMP1::Draw(CGuiRenderCommandState& state,
                                  CGameRenderCommandState& gameState) const {
  if (!mFullyLoaded) {
    return;
  }
  const float fade = mTransitionTime == 0.f ? 1.f : mTransitionTime * 2.f;
  float frameAlpha = 0.f;
  float offset = 0.f;
  if (mScreen.get() != nullptr && mScreen->GetCanDraw()) {
    if (IsPauseScreen(mNextScreen)) {
      frameAlpha = mFadeWithScreen ? rstl::min_val(fade, mScreen->GetAlpha()) : 1.f;
    } else {
      frameAlpha = fade;
    }
    const float transition = mCurrentScreen == mNextScreen ? 1.f : fade;
    const float outOfHelmet = mScreen->GetOutOfHelmetFactor();
    mScreen->Draw(state, gameState, transition, frameAlpha, outOfHelmet);
    offset = outOfHelmet * 15.f;
  }
  mLoadedInstructions->Draw(state, 0.f, 0.0006103497f,
                            CGuiWidgetDrawParms(frameAlpha, CVector3f(0.f, 0.f, -offset), false));
}

void CPauseScreenManagerMP1::SetColorAssistModeForTextPanes(EColorAssistMode mode) {
  if (mLoadedPauseScreen != nullptr) {
    mLoadedPauseScreen->SetColorAssistModeForTextPanes(mode);
  }
  if (mLoadedInstructions != nullptr) {
    mLoadedInstructions->SetColorAssistModeForTextPanes(mode);
  }
}

bool CPauseScreenManagerMP1::WantsToEnterMapScreen() const {
  return mFullyLoaded && mCurrentScreen == kPS_Map && mNextScreen == kPS_Map;
}

bool CPauseScreenManagerMP1::WantsToEnterGameplay() const {
  return mFullyLoaded && mCurrentScreen == kPS_Gameplay && mNextScreen == kPS_Gameplay;
}

float CPauseScreenManagerMP1::GetOutOfHelmetFactor() const {
  return mScreen.get() != nullptr ? mScreen->GetOutOfHelmetFactor() : 0.f;
}

void CPauseScreenManagerMP1::InitializeInstructionsFrame() {
  mTextPaneL1 = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_l1"));
  mTextPaneR = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_r"));
  mTextPaneA = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_a"));
  mTextPaneB = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_b"));
  mTextPaneReturn =
      static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_return"));
  mTextPaneNext = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_next"));
  mTextPaneBack = static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_back"));
  mTextPaneA->TextSupport().SetTextByStringId("[500EC6A0]_OptionsScreenInstructionPanelLabel",
                                              false, CGuiTextSupport::kFR_No);
  mTextPaneA->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
  mTextPaneB->TextSupport().SetTextByStringId("[500EC6A0]_LogBookScreenInstructionPanelLabel",
                                              false, CGuiTextSupport::kFR_No);
  mTextPaneB->TextSupport().SetFontColor(gpTweakGuiColors->GetPauseItemBlueColor());
  mTextPaneA->SetColor(CColor4f());
  mTextPaneB->SetColor(CColor4f());

  CColor4f legendColor = gpTweakGuiColors->GetPauseItemBlueColor();
  legendColor.SetAlpha(legendColor.GetAlpha() * 0.75f);
  mTextPaneNextText =
      static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_nexttext"));
  mTextPaneNextText->TextSupport().SetTextByStringId("[500EC6A0]_LegendBack", false,
                                                     CGuiTextSupport::kFR_No);
  mTextPaneNextText->TextSupport().SetFontColor(legendColor);
  mTextPaneBackText =
      static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_backtext"));
  mTextPaneBackText->TextSupport().SetTextByStringId("[500EC6A0]_LegendNext", false,
                                                     CGuiTextSupport::kFR_No);
  mTextPaneBackText->TextSupport().SetFontColor(legendColor);
  mTextPaneExitText =
      static_cast< CGuiTextPane* >(mLoadedInstructions->FindWidget("textpane_exittext"));
  mTextPaneExitText->TextSupport().SetTextByStringId("[500EC6A0]_LegendExit", false,
                                                     CGuiTextSupport::kFR_No);
  mTextPaneExitText->TextSupport().SetFontColor(legendColor);
  SetText(mTextPaneL1, "[500EC6A0]_ShiftLeftButton");
  SetText(mTextPaneR, "[500EC6A0]_ShiftRightButton");
  SetText(mTextPaneReturn, "[500EC6A0]_ExitButton");
  SetText(mTextPaneNext, "[500EC6A0]_NextButton");
  SetText(mTextPaneBack, "[500EC6A0]_BackButton");
}

CPauseScreenMP1* CPauseScreenManagerMP1::NewPauseScreen(EPauseScreen screen,
                                                        const CStateManager& mgr,
                                                        CGuiFrame& frame) const {
  switch (screen) {
  case kPS_LogBook:
    return NEW CLogBookScreenMP1(this, mgr, frame);
  case kPS_Options:
    return NEW COptionsScreenMP1(this, mgr, frame);
  case kPS_Inventory: {
    const CPlayerStateMP1* const playerState = GameLogicMP1(mgr).GetPlayerState();
    return NEW CInventoryScreenMP1(this, mgr, *playerState, frame, mSuits, mBallSuits);
  }
  default:
    return nullptr;
  }
}
