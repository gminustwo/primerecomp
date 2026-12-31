#include "MetroidPrime/Components/CFrontEndManagerGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSaveSlotGOC.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSlotSelectActionPayload.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skLoaded = {0x601def6c};
static const NScriptMsg::EScriptEvent skLoadFailed = {0x1d794661};
static const NScriptMsg::EScriptEvent skCopied = {0x765d18a4};
static const NScriptMsg::EScriptEvent skErased = {0x499ec0f9};
static const NScriptMsg::EScriptEvent skOptionsSaving = {0x352c20b6};
static const NScriptMsg::EScriptEvent skOptionsUnchanged = {0xc006d19c};
static const NScriptMsg::EScriptEvent skSaved = {0xa0ec0bc5};
static const NScriptMsg::EScriptEvent skSlotIndex = {0x19158258};
static const NScriptMsg::EScriptEvent skSlotStatus = {0x09b7809d};
static NScriptMsg::EScriptLink skSL_SaveSlot0 = {0x1ffa047a};
static NScriptMsg::EScriptLink skSL_SaveSlot1 = {0xeef5b7f7};
static NScriptMsg::EScriptLink skSL_SaveSlot2 = {0x8e4688ee};
static const NScriptMsg::EScriptLink skSL_ConfirmText = {0x74d2f95e};
static const rstl::string skCopyText = rstl::string_l("FE_DialogCopy");
static const rstl::string skEraseText = rstl::string_l("FE_DialogErase");

static inline CMessageTableManager::STextParam NumberParam(int number) {
  CMessageTableManager::STextParam param;
  param.mNumber = CMessageTableManager::SInteger{number, 1};
  return param;
}

COMPONENT_CASTS_SOURCE(CFrontEndManagerGOC, 0x8f472283)

COMPONENT_TYPE_SOURCE(CFrontEndManagerGOC, 0x8f472283)

COMPONENT_INTERFACE_SOURCE(CFrontEndManagerGOC, 0x8f472283)

void CFrontEndManagerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x7e14f19:
    OnAction_LoadSaveSlot(mgr, msg);
    break;
  case 0xf6755e7:
    OnAction_SetSlotScreenType(mgr, msg, PayloadOf< SLdrSlotSelectActionPayload >(msg));
    break;
  case 0x142e0b0e:
    OnAction_RetrySaveData(mgr, msg);
    break;
  case 0x16dd6e29:
    OnAction_LoadSaveData(mgr, msg);
    break;
  case 0x177caf7d:
    OnAction_EraseSaveSlot(mgr, msg);
    break;
  case 0x1a64833e:
    OnAction_QuerySaveSlotIndex(mgr, msg);
    break;
  case 0x230dfd9e:
    OnAction_HighlightSaveSlot(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x28c1da53:
    OnAction_SetupCopyConfirm(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x43ffc8d4:
    OnAction_CopySaveSlot(mgr, msg);
    break;
  case 0x4838370a:
    OnAction_DeleteSaveData(mgr, msg);
    break;
  case 0x484abad7:
    OnAction_SetupEraseConfirm(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4de6682d:
    OnAction_QuerySaveSlotStatus(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xcbf7ff03:
    OnAction_StartGame(mgr, msg);
    break;
  case 0xdd5f8958:
    OnAction_SaveGameOptionsIfChanged(mgr, msg);
    break;
  case 0xdee979f8:
    OnAction_QueryPasteSlotStatus(mgr, msg);
    break;
  case 0xe3e29159:
    OnAction_SetDifficulty(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  }
}

void CFrontEndManagerGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CFrontEndManagerGOC::OnAction_DEBUG_ClearSaveData(CStateManager& mgr, const CScriptMsg& msg) {}

CFrontEndManagerGOC::CFrontEndManagerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CFrontEndManagerGOC::Think)
, mSlotScreen(0)
, mState(kS_Invalid)
, mFlowMessage(NGameFlow::kGFM_None)
, mConfirmTextId(kInvalidUniqueId)
, mCurrentSlot(-1)
, mCopySlot(-1)
, mPasteSlot(-1)
, mHasNewGameSlot(false) {}

CFrontEndManagerGOC::~CFrontEndManagerGOC() {}

void CFrontEndManagerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mState = kS_FindLinks;
}

void CFrontEndManagerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active) {
    mState = kS_FindLinks;
    return;
  }
  mLoadGame.reset();
  if (mFlowMessage == NGameFlow::kGFM_Unknown0) {
    mgr.GameInstanceState()->GameFlowRequests().QueueGameFlowMessage(NGameFlow::kGFM_Unknown0);
  }
  mFlowMessage = NGameFlow::kGFM_None;
}

void CFrontEndManagerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mLoadGame.reset();
}

void CFrontEndManagerGOC::OnAction_StartGame(CStateManager& mgr, const CScriptMsg& msg) {
  mFlowMessage = NGameFlow::kGFM_Unknown0;
}

void CFrontEndManagerGOC::OnAction_SetSlotScreenType(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrSlotSelectActionPayload& payload) {
  if (mCurrentSlot == -1) {
    SetCurrentSaveSlot(mgr, mgr.GetGameState().GetSystemState().GetCurrentSaveGameSlot());
  }
  const int current = mCurrentSlot;
  if (!IsSaveSlotValid(current)) {
    return;
  }
  const int screen = int(payload.mSlotSelectType);
  if (screen == kSS_Paste) {
    mCopySlot = current;
    bool pickFirst = mPasteSlot == -1;
    int picked = -1;
    for (int i = 0; i < 3; ++i) {
      if (CSaveSlotGOC* const slot = SaveSlot(mgr, mSaveSlotIds.data()[i])) {
        if (slot->GetSlotType() != CSaveSlotGOC::kST_NewGame) {
          slot->SetState(mgr, CSaveSlotGOC::kSSU_2);
        } else if (pickFirst || mPasteSlot == i) {
          pickFirst = false;
          picked = i;
          slot->SetState(mgr, CSaveSlotGOC::kSSU_0);
        } else {
          pickFirst = false;
          slot->SetState(mgr, CSaveSlotGOC::kSSU_1);
        }
      }
    }
    mSlotScreen = int(payload.mSlotSelectType);
    if (picked != -1) {
      HighlightSaveSlot(mgr, picked);
    }
  } else if (screen == kSS_Select) {
    for (int i = 0; i < 3; ++i) {
      if (CSaveSlotGOC* const slot = SaveSlot(mgr, mSaveSlotIds.data()[i])) {
        slot->SetState(mgr, current != i ? CSaveSlotGOC::kSSU_1 : CSaveSlotGOC::kSSU_0);
      }
    }
    mPasteSlot = -1;
    mSlotScreen = int(payload.mSlotSelectType);
    HighlightSaveSlot(mgr, current);
  } else {
    mSlotScreen = screen;
  }
}

void CFrontEndManagerGOC::OnAction_HighlightSaveSlot(CStateManager& mgr, const CScriptMsg& msg,
                                                     const SLdrIntActionPayload& payload) {
  HighlightSaveSlot(mgr, payload.x8_);
}

void CFrontEndManagerGOC::OnAction_SetupCopyConfirm(CStateManager& mgr, const CScriptMsg& msg) {
  if (CTextPaneGOC* const pane = TextPane(mgr, mConfirmTextId)) {
    rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
    params.push_back(NumberParam(mCurrentSlot + 1));
    params.push_back(NumberParam(mPasteSlot + 1));
    pane->SetText(mgr, skCopyText, params);
  }
}

void CFrontEndManagerGOC::OnAction_SetupEraseConfirm(CStateManager& mgr, const CScriptMsg& msg) {
  if (CTextPaneGOC* const pane = TextPane(mgr, mConfirmTextId)) {
    rstl::reserved_vector< CMessageTableManager::STextParam, 5 > params;
    params.push_back(NumberParam(mCurrentSlot + 1));
    pane->SetText(mgr, skEraseText, params);
  }
}

void CFrontEndManagerGOC::OnAction_LoadSaveData(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_WaitForLoad) {
    mState = kS_LoadSaveData;
  }
}

void CFrontEndManagerGOC::OnAction_DeleteSaveData(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_Failed) {
    mLoadGame->TryDeleteCorruptedFile();
    mState = kS_LoadSaveData;
  }
}

void CFrontEndManagerGOC::OnAction_RetrySaveData(CStateManager& mgr, const CScriptMsg& msg) {
  if (mState == kS_Failed) {
    mLoadGame.reset();
    mState = kS_LoadSaveData;
  }
}

void CFrontEndManagerGOC::OnAction_LoadSaveSlot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsSaveSlotValid(mCurrentSlot)) {
    mState = kS_StartSlot;
  }
}

void CFrontEndManagerGOC::OnAction_CopySaveSlot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsSaveSlotValid(mCopySlot) && IsSaveSlotValid(mPasteSlot)) {
    mLoadGame->CopySlot(mgr.GetGameState(), mCopySlot, mPasteSlot);
    SetCurrentSaveSlot(mgr, mPasteSlot);
    mState = kS_LoadSaveData;
  }
}

void CFrontEndManagerGOC::OnAction_EraseSaveSlot(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsSaveSlotValid(mCurrentSlot)) {
    mLoadGame->EraseSlot(mgr.GetGameState(), mCurrentSlot);
    mState = kS_LoadSaveData;
  }
}

void CFrontEndManagerGOC::OnAction_QuerySaveSlotIndex(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsSaveSlotValid(mCurrentSlot)) {
    SendSlotIndexEvent(mgr, mCurrentSlot);
  }
}

void CFrontEndManagerGOC::OnAction_QuerySaveSlotStatus(CStateManager& mgr, const CScriptMsg& msg) {
  SendSlotStatusEvent(mgr, mCurrentSlot);
}

void CFrontEndManagerGOC::OnAction_QueryPasteSlotStatus(CStateManager& mgr, const CScriptMsg& msg) {
  SendSlotStatusEvent(mgr, mPasteSlot);
}

void CFrontEndManagerGOC::OnAction_SaveGameOptionsIfChanged(CStateManager& mgr, const CScriptMsg& msg) {
  if (mLoadGame.get() != nullptr && mLoadGame->IsFinished()) {
    if (mLoadGame->SaveGameOptionsIfChanged(mgr.GetGameState())) {
      QueueScriptMsgs(skOptionsSaving, mgr);
      mState = kS_LoadSaveData;
    } else {
      QueueScriptMsgs(skOptionsUnchanged, mgr);
    }
  }
}

void CFrontEndManagerGOC::OnAction_SetDifficulty(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrIntActionPayload& payload) {
  mgr.GameState().SetDifficulty(payload.x8_);
}

void CFrontEndManagerGOC::Think(CStateManager& mgr, float dt) {
  if (mState == kS_StartSlot) {
    if (!mgr.IsAutoSaving()) {
      SaveSlot(mgr, mSaveSlotIds.data()[mCurrentSlot])->SetupReboot(mgr);
      mState = kS_Rebooting;
    }
  } else if (mState == kS_LoadSaveData) {
    UpdateLoadGame(mgr, dt);
  } else if (mState == kS_FindLinks) {
    RefreshLinks(mgr);
  }
}

void CFrontEndManagerGOC::SetCurrentSaveSlot(CStateManager& mgr, int slot) {
  mCurrentSlot = slot;
  SendSlotIndexEvent(mgr, slot);
}

bool CFrontEndManagerGOC::IsSaveSlotValid(int slot) {
  return uint(slot) < 3;
}

CSaveSlotGOC* CFrontEndManagerGOC::SaveSlot(CStateManager& mgr, TUniqueId id) const {
  return CSaveSlotGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

CTextPaneGOC* CFrontEndManagerGOC::TextPane(CStateManager& mgr, TUniqueId id) const {
  return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

void CFrontEndManagerGOC::HighlightSaveSlot(CStateManager& mgr, int slot) {
  if (!IsSaveSlotValid(slot)) {
    return;
  }
  if (mSlotScreen == kSS_Paste) {
    if (CSaveSlotGOC* const saveSlot = SaveSlot(mgr, mSaveSlotIds.data()[slot])) {
      saveSlot->PushAbilities(mgr, false, false);
    }
    mPasteSlot = slot;
  } else if (mSlotScreen == kSS_Select) {
    if (CSaveSlotGOC* const saveSlot = SaveSlot(mgr, mSaveSlotIds.data()[slot])) {
      const bool used = saveSlot->GetSlotType() != CSaveSlotGOC::kST_NewGame;
      saveSlot->PushAbilities(mgr, used && mHasNewGameSlot, used);
    }
    SetCurrentSaveSlot(mgr, slot);
  }
}

void CFrontEndManagerGOC::SendSlotIndexEvent(CStateManager& mgr, int slot) {
  const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
  const SConnectionRange connections = GetConnectionRange(skSlotIndex, ETypedefInterfaceType(0xceae520));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (int(static_cast< const SLdrIntEventCriteria& >(*it->mCriteria).x8_) == slot) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CFrontEndManagerGOC::SendSlotStatusEvent(CStateManager& mgr, int slot) {
  const bool used =
      IsSaveSlotValid(slot) && SaveSlot(mgr, mSaveSlotIds.data()[slot])->GetSlotType() != CSaveSlotGOC::kST_NewGame;
  const NScriptMsg::SOriginator originator(GetUniqueId(), EntityGOC()->Placement().mTransform);
  const SConnectionRange connections = GetConnectionRange(skSlotStatus, ETypedefInterfaceType(0xbcb6fefa));
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    if (used == static_cast< const SLdrBoolEventCriteria& >(*it->mCriteria).x8_) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

void CFrontEndManagerGOC::SaveFileLoaded() {
  if (mLoadGame.get() != nullptr) {
    mLoadGame->IsFinished();
  }
}

void CFrontEndManagerGOC::RefreshLinks(CStateManager& mgr) {
  static const NScriptMsg::EScriptLink skLinks[] = {skSL_SaveSlot0, skSL_SaveSlot1, skSL_SaveSlot2};
  mSaveSlotIds.clear();
  for (const NScriptMsg::EScriptLink& link : skLinks) {
    mSaveSlotIds.push_back(
        FindLinkedComponent(mgr.GetObjectManager(), link, EComponentInterfaceType(0x8b306e38))); // CSaveSlotGOC
  }
  mConfirmTextId =
      FindLinkedComponent(mgr.GetObjectManager(), skSL_ConfirmText, EComponentInterfaceType(0x47f1169b)); // CTextPaneGOC
  mState = kS_WaitForLoad;
}

void CFrontEndManagerGOC::UpdateSaveInfo(CStateManager& mgr) {
  mHasNewGameSlot = false;
  for (const TUniqueId& id : mSaveSlotIds) {
    if (CSaveSlotGOC* const slot = SaveSlot(mgr, id)) {
      slot->UpdateSaveInfo(mgr, mLoadGame);
      mHasNewGameSlot |= slot->GetSlotType() == CSaveSlotGOC::kST_NewGame;
    }
  }
}

void CFrontEndManagerGOC::UpdateLoadGame(CStateManager& mgr, float dt) {
  bool copying = false;
  bool erasing = false;
  bool saving = false;
  if (mLoadGame.get() == nullptr) {
    mLoadGame.reset(NEW CLoadGame());
  } else if (!mLoadGame->IsFinished()) {
    copying = mLoadGame->IsCopying();
    erasing = mLoadGame->IsErasing();
    saving = mLoadGame->IsSaving();
    mLoadGame->Update(dt, mgr.GetGameState());
  }
  if (mLoadGame->IsFailedRead()) {
    QueueScriptMsgs(skLoadFailed, mgr);
    mState = kS_Failed;
    return;
  }
  if (!mLoadGame->IsFinished()) {
    return;
  }
  if (!copying && !erasing && !saving) {
    mLoadGame->UpdateGameOptionsFromSavedCache(mgr.GameState().GameOptionsPtr());
    QueueScriptMsgs(skLoaded, mgr);
  }
  UpdateSaveInfo(mgr);
  if (copying) {
    QueueScriptMsgs(skCopied, mgr);
  } else if (erasing) {
    QueueScriptMsgs(skErased, mgr);
  } else if (saving) {
    QueueScriptMsgs(skSaved, mgr);
  }
  mState = kS_Idle;
}

COMPONENT_CONSTRUCT(CFrontEndManagerGOC)
COMPONENT_SIZE(CFrontEndManagerGOC)
