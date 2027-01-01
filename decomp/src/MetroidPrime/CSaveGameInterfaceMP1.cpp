#include "MetroidPrime/CSaveGameInterfaceMP1.hpp"

#include "GuiSys/CGuiTableGroup.hpp"
#include "GuiSys/CGuiTextPane.hpp"
#include "GuiSys/CGuiWidgetDrawParms.hpp"
#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/NMP1AudioSounds.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NInputConverterMP1.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/Player/CGameStateMP1.hpp"
#include "MetroidPrime/Tweaks/CTweakGuiColorsMP1.hpp"
#include "rstl/string.hpp"

#define NEW new ("NA", nullptr)
// The key that the game's texts have in front of their names.
#define TEXT_ID(name) "[19C3F7F7]_" name

CSaveGameInterfaceMP1* CSaveGameInterfaceMP1::sActiveInterface;

CSaveGameInterfaceMP1* CSaveGameInterfaceMP1::GetActiveSaveGameInterface() { return sActiveInterface; }

CSaveGameInterfaceMP1::CSaveGameInterfaceMP1(EMode mode)
: mStrings(0)
, mLoadedFrame(nullptr)
, mTextPaneMessage(nullptr)
, mTableGroupChoices(nullptr)
, mTextPaneChoices{nullptr, nullptr, nullptr, nullptr}
, mMode(mode)
, mCardMenu(kCM_None)
, x78_(-1)
, x7c_(-1)
, mResult(kR_None)
, mChooseSound(IsSaveMode(mode) ? NMP1AudioSounds::SFXui_x_invchoos_00_oneshot
                                : NMP1AudioSounds::SFXui2_x_invchoos_00_oneshot)
, mSelectSound(IsSaveMode(mode) ? NMP1AudioSounds::SFXui_x_invsel_00_oneshot
                                : NMP1AudioSounds::SFXui2_x_invsel_00_oneshot)
, mBackSound(IsSaveMode(mode) ? NMP1AudioSounds::SFXui_x_invback_00_oneshot
                              : NMP1AudioSounds::SFXui2_x_invback_00_oneshot)
, mLoaded(false)
, mAutoSaving(false)
, mMenuChanged(false)
, mAutoSaveOff(false)
, mVisible(false)
, mResetRequested(false)
, mSaveRequested(false)
, mLeaveRequested(false)
, mSaveAgainRequested(false) {
  if (mode != kM_GameCompleted) {
    mFrame = TCachedToken< CGuiFrame >(gpResourceStore->GetObj("FRME_GenericMenu"));
    mFrame->Lock();
  }
  sActiveInterface = this;
}

bool CSaveGameInterfaceMP1::IsSaveMode(EMode mode) { return mode == kM_SaveStation || mode == kM_GameCompleted; }

CSaveGameInterfaceMP1::~CSaveGameInterfaceMP1() {
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->ReleaseSceneNodeProxies();
  }
  sActiveInterface = nullptr;
}

CSaveGameInterfaceMP1::EResult CSaveGameInterfaceMP1::Update(CStateManager& mgr, float dt) {
  if (!CheckLoadComplete(mgr)) {
    return kR_None;
  }
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->Touch(*gpResourceStore, *gpResourceFactory, CObjectId::Invalid(),
                        mgr.SceneManager()->GetMasterScene(), NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
    mLoadedFrame->Update(dt);
  }
  if (mResetRequested) {
    mResetRequested = false;
    Reset(mgr);
  } else if (mSaveRequested && mSaveGameManager->GetState() == CSaveGameManager::kS_Loaded) {
    mSaveRequested = false;
    UpdateBaseGameStateForSave(mgr);
    mSaveGameManager->CopyFromGameState(mgr.GameState(), mgr.GetGameState().GetSystemState().GetCurrentSaveGameSlot(),
                                        CSaveGameManager::kSSS_Yes);
    mSaveGameManager->TrySave(mgr.GetGameState());
  } else if (mSaveAgainRequested && mSaveGameManager->GetState() == CSaveGameManager::kS_Loaded) {
    mSaveAgainRequested = false;
    mSaveGameManager->TrySave(mgr.GetGameState());
  } else if (mLeaveRequested) {
    mLeaveRequested = false;
    mResult = kR_NotSaved;
  }
  mSaveGameManager->Update(dt);

  const CSaveGameManager::EState state = mSaveGameManager->GetState();
  const CSaveGameManager::EErrorCode error = mSaveGameManager->GetErrorCode();
  if (state == CSaveGameManager::kS_Saved) {
    if (mAutoSaving) {
      Reset(mgr);
      mAutoSaving = false;
      mResult = kR_AutoSaved;
    } else {
      mResult = kR_Saved;
    }
  }

  const ECardMenu lastMenu = mCardMenu;
  mCardMenu = GetDesiredCardMenu();
  if (lastMenu != mCardMenu || mMenuChanged) {
    UpdateMenu();
  }
  if (mResult == kR_None && state == CSaveGameManager::kS_FailedLoad && error == CSaveGameManager::kEC_NoFile) {
    mSaveGameManager->TryCreateInitial(mgr.GetGameState());
    return kR_None;
  }
  return mResult;
}

bool CSaveGameInterfaceMP1::CheckLoadComplete(const CStateManager& mgr) {
  if (mLoaded) {
    return true;
  }
  if (mMode != kM_GameCompleted) {
    if (mLoadedFrame != nullptr) {
      return true;
    }
    if (!mFrame->TryToCache()) {
      return false;
    }
    mLoadedFrame = mFrame->GetLast();
    mTextPaneMessage = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_message"));
    mTableGroupChoices = static_cast< CGuiTableGroup* >(mLoadedFrame->FindWidget("tablegroup_choices"));
    mTextPaneChoices[0] = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_choice0"));
    mTextPaneChoices[1] = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_choice1"));
    mTextPaneChoices[2] = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_choice2"));
    mTextPaneChoices[3] = static_cast< CGuiTextPane* >(mLoadedFrame->FindWidget("textpane_choice3"));
    mTableGroupChoices->SetMenuAdvanceCallback(
        TFunctorR< void, CGuiTableGroup* const >(this, &CSaveGameInterfaceMP1::OnMenuAdvance));
    mTableGroupChoices->SetMenuSelectionChangeCallback(
        TFunctorR< void, CGuiTableGroup* const, const int >(this, &CSaveGameInterfaceMP1::OnMenuSelectionChange));
  }
  const CGameState& gameState = mgr.GetGameState();
  mSaveGameManager.reset(NEW CSaveGameManager(gameState));
  if (IsSaveMode(mMode)) {
    mSaveGameManager->TryOpenExisting();
  }
  mCardMenu = GetDesiredCardMenu();
  UpdateMenu();
  mLoaded = true;
  return true;
}

void CSaveGameInterfaceMP1::Reset(const CStateManager& mgr) {
  mAutoSaveOff = false;
  mSaveGameManager.reset();
  const CGameState& gameState = mgr.GetGameState();
  mSaveGameManager.reset(NEW CSaveGameManager(gameState));
  mCardMenu = kCM_None;
  mResult = kR_None;
  mSaveGameManager->TryOpenExisting();
  UpdateMenu();
}

void CSaveGameInterfaceMP1::UpdateBaseGameStateForSave(CStateManager& mgr) {
  CGameState& gameState = mgr.GameState();
  if (mMode == kM_GameCompleted) {
    gameState.PreSave(gameState.GetUniverseInfo()->GetStartArea());
    gpGameState->SetGameCompleted(true);
  } else {
    gameState.PreSave(mgr.AreaManager()->GetCurrentAreaAssetId());
    const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
    static const rstl::string skNoName(rstl::string_l(""));
    gameState.SetSavePointName(logic.WorldExists() ? logic.GetWorld()->IGetStringTableEntry() : skNoName);
  }
}

CSaveGameInterfaceMP1::ECardMenu CSaveGameInterfaceMP1::GetDesiredCardMenu() const {
  const CSaveGameManager::EState state = mSaveGameManager->GetState();
  const CSaveGameManager::EErrorCode error = mSaveGameManager->GetErrorCode();
  if (CSaveGameManager::IsAsyncState(state)) {
    if (state == CSaveGameManager::kS_CreatingInitial) {
      return kCM_Creating;
    }
    return CSaveGameManager::IsAsyncReadingState(state) ? kCM_Reading : kCM_Writing;
  }
  if (state == CSaveGameManager::kS_Loaded) {
    return kCM_SaveReady;
  }
  switch (int(error)) {
  case 1:
    return kCM_Four;
  case 2:
    return kCM_Five;
  case CSaveGameManager::kEC_CorruptedFile:
    return kCM_Corrupted;
  default:
    return kCM_None;
  }
}

void CSaveGameInterfaceMP1::UpdateMenu() {
  if (mMode == kM_GameCompleted) {
    return;
  }
  const char* message = nullptr;
  const char* choice0 = nullptr;
  const char* choice1 = nullptr;
  const char* choice2 = nullptr;
  mMenuChanged = false;
  switch (mCardMenu) {
  case kCM_Writing:
  case kCM_Creating:
    message = TEXT_ID("StatusWriting");
    break;
  case kCM_Corrupted:
    message = TEXT_ID("CorruptedFile");
    choice0 = TEXT_ID("ChoiceDeleteCorruptedFile");
    choice1 = TEXT_ID("ChoiceContinueWithoutSave");
    choice2 = TEXT_ID("ChoiceRetry");
    break;
  case kCM_SaveReady:
    if (IsSaveMode(mMode)) {
      message = TEXT_ID("SaveFile");
      choice0 = TEXT_ID("ChoiceYes");
      choice1 = TEXT_ID("ChoiceNo");
    }
    break;
  default:
    break;
  }
  mTextPaneMessage->TextSupport().SetTextByStringId(message, false, CGuiTextSupport::kFR_No);
  mTextPaneChoices[0]->TextSupport().SetTextByStringId(choice0, false, CGuiTextSupport::kFR_No);
  mTextPaneChoices[1]->TextSupport().SetTextByStringId(choice1, false, CGuiTextSupport::kFR_No);
  mTextPaneChoices[2]->TextSupport().SetTextByStringId(choice2, false, CGuiTextSupport::kFR_No);
  mTextPaneChoices[3]->TextSupport().SetTextByStringId(nullptr, false, CGuiTextSupport::kFR_No);
  mTextPaneChoices[0]->SetIsEnabled(choice0 != nullptr);
  mTextPaneChoices[1]->SetIsEnabled(choice1 != nullptr);
  mTextPaneChoices[2]->SetIsEnabled(choice2 != nullptr);
  mTextPaneChoices[3]->SetIsEnabled(false);
  mTableGroupChoices->SetUserSelection(0);
  mTableGroupChoices->SetIsActive(choice0 != nullptr || choice1 != nullptr || choice2 != nullptr);
  UpdateMenuHighlights();
  mVisible = message != nullptr;
}

void CSaveGameInterfaceMP1::ProcessControllerInput(const CStateManager& mgr, const CFinalInput& input) {
  if (mLoadedFrame != nullptr) {
    mLoadedFrame->ProcessControllerInput(NInputConverterMP1::ConvertFinalInputToWidgetInput(mgr, input));
  }
}

void CSaveGameInterfaceMP1::Draw(CGuiRenderCommandState& state) const {
  if (mVisible && mLoadedFrame != nullptr) {
    mLoadedFrame->Draw(state, 0.f, 0.0006103497f, CGuiWidgetDrawParms::Default());
  }
}

bool CSaveGameInterfaceMP1::IsSaving() const { return mCardMenu == kCM_Writing || mCardMenu == kCM_Creating; }

bool CSaveGameInterfaceMP1::ChoiceMade(const CStateManager& mgr, int choice) {
  if (!CheckLoadComplete(mgr)) {
    return false;
  }
  ChoiceMadeInternal(choice);
  return true;
}

void CSaveGameInterfaceMP1::ChoiceMadeInternal(int choice) {
  CObjectId sound = CObjectId::Invalid();
  switch (mCardMenu) {
  case kCM_Corrupted:
    switch (choice) {
    case 0:
      mSaveGameManager->TryDeleteCorruptedFile();
      sound = mChooseSound;
      break;
    case 1:
      if (IsSaveMode(mMode)) {
        mResult = kR_NotSaved;
      }
      sound = mBackSound;
      break;
    case 2:
      mResetRequested = true;
      sound = mChooseSound;
      break;
    }
    break;
  case kCM_SaveReady:
    if (mMode != kM_Load) {
      switch (choice) {
      case 0:
        mSaveRequested = true;
        sound = mChooseSound;
        break;
      case 1:
        mResult = kR_NotSaved;
        sound = mBackSound;
        break;
      case 2:
        mSaveAgainRequested = true;
        sound = mChooseSound;
        break;
      }
    }
    break;
  default:
    break;
  }
  if (sound != CObjectId::Invalid()) {
    NMP1AudioUtils::CSfxManager::SfxStart(sound, 127, 64, true, 127, false, 0);
  }
}

void CSaveGameInterfaceMP1::OnMenuAdvance(CGuiTableGroup* const) {
  ChoiceMadeInternal(mTableGroupChoices->GetUserSelection());
}

void CSaveGameInterfaceMP1::OnMenuSelectionChange(CGuiTableGroup* const, const int) {
  UpdateMenuHighlights();
  NMP1AudioUtils::CSfxManager::SfxStart(mSelectSound, 127, 64, true, 127, false, 0);
}

void CSaveGameInterfaceMP1::AutoSave(CStateManager& mgr) {
  if (!mAutoSaveOff) {
    mAutoSaving = true;
    Save(mgr);
  }
}

void CSaveGameInterfaceMP1::Save(CStateManager& mgr) {
  UpdateBaseGameStateForSave(mgr);
  mSaveGameManager->TrySave(mgr.GetGameState());
}

void CSaveGameInterfaceMP1::UpdateMenuHighlights() {
  mTableGroupChoices->UpdateWorkerHighlights(gpTweakGuiColors->GetTableSelectedColor(),
                                             gpTweakGuiColors->GetTableUnselectedColor());
}
