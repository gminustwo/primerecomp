#include "MetroidPrime/Components/CSaveSlotGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CLoadGame.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/ISaveSlot_GameTypeSpecificGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSaveSlot.hpp"
#include "rstl/string.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_State0 = {0xaf863bc3};
static const NScriptMsg::EScriptEvent skSE_State1 = {0xf0f3d0fc};
static const NScriptMsg::EScriptEvent skSE_State2 = {0x0a78d4f6};
static const NScriptMsg::EScriptEvent skSE_NewGame = {0xbc03c1ce};
static const NScriptMsg::EScriptEvent skSE_CompletedGame = {0x442dd347};
static const NScriptMsg::EScriptEvent skSE_StartedGame = {0x5c3c32c0};
static const NScriptMsg::EScriptEvent skSE_Updated = {0x5373cfac};
static const NScriptMsg::EScriptEvent skSE_FirstOn = {0x93302c95};
static const NScriptMsg::EScriptEvent skSE_FirstOff = {0xfae5410c};
static const NScriptMsg::EScriptEvent skSE_SecondOn = {0x30f7bd70};
static const NScriptMsg::EScriptEvent skSE_SecondOff = {0x7af884ff};
static const NScriptMsg::EScriptLink skSL_TextPanes = {0xbdafc9c4};
static const NScriptMsg::EScriptLink skSL_SaveSlotGTS = {0x64ae19fe};

COMPONENT_CASTS_SOURCE(CSaveSlotGOC, 0x8b306e38)

COMPONENT_TYPE_SOURCE(CSaveSlotGOC, 0x8b306e38)

COMPONENT_INTERFACE_SOURCE(CSaveSlotGOC, 0x8b306e38)

void CSaveSlotGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  }
}

void CSaveSlotGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSaveSlotGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CSaveSlotGOC::CSaveSlotGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mState(kSSU_Invalid)
, mSlotType(kST_Invalid)
, mStartAreaId(CObjectId::Invalid())
, mSaveSlotGTSId(kInvalidUniqueId) {}

CSaveSlotGOC::~CSaveSlotGOC() {}

void CSaveSlotGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  FindLinkedComponents(mgr.GetObjectManager(), skSL_TextPanes, EComponentInterfaceType(0x47f1169b), mTextPaneIds);
  mSaveSlotGTSId = FindLinkedComponent(mgr.GetObjectManager(), skSL_SaveSlotGTS, EComponentInterfaceType(0x257a5c9a));
}

void CSaveSlotGOC::SetState(CStateManager& mgr, ESaveSlotUsability state) {
  switch (state) {
  case kSSU_0:
    QueueScriptMsgs(skSE_State0, mgr);
    break;
  case kSSU_1:
    QueueScriptMsgs(skSE_State1, mgr);
    break;
  case kSSU_2:
    QueueScriptMsgs(skSE_State2, mgr);
    break;
  default:
    break;
  }
  mState = state;
}

void CSaveSlotGOC::UpdateSaveInfo(CStateManager& mgr, const rstl::single_ptr< CLoadGame >& loadGame) {
  const CGameState* const gameState = loadGame->GetGameState(Properties< SLdrSaveSlot >().x18_);
  if (gameState != nullptr) {
    mSlotType = CalculateSlotType(gameState);
    mStartAreaId = gameState->GetSavePointId();
  } else {
    mSlotType = kST_NewGame;
    mStartAreaId = Properties< SLdrSaveSlot >().x8_;
  }
  for (rstl::vector< TUniqueId >::const_iterator id = mTextPaneIds.begin(); id != mTextPaneIds.end(); ++id) {
    if (CTextPaneGOC* const textPane = TextPane(mgr, *id)) {
      switch (mSlotType) {
      case kST_NewGame:
        textPane->SetText(mgr, rstl::string_l("FE_NewGame"));
        break;
      case kST_CompletedGame:
        textPane->SetText(mgr, rstl::string_l("FE_CompletedGame"));
        break;
      case kST_Started: {
        const rstl::string& name = gameState->GetSavePointName();
        if (!name.empty()) {
          textPane->SetText(mgr, name);
        }
        break;
      }
      default:
        break;
      }
    }
  }
  if (ISaveSlot_GameTypeSpecificGOC* const slot = SaveSlotGTS(mgr)) {
    slot->UpdateSaveInfo(mgr, gameState);
  }
  static const NScriptMsg::EScriptEvent skTypeEvents[] = {skSE_NewGame, skSE_CompletedGame, skSE_StartedGame};
  QueueScriptMsgs(skTypeEvents[mSlotType], mgr);
  QueueScriptMsgs(skSE_Updated, mgr);
}

CSaveSlotGOC::ESlotType CSaveSlotGOC::CalculateSlotType(const CGameState* gameState) const {
  if (gameState == nullptr) {
    return kST_NewGame;
  }
  const IExtendedGameState* const extended = gameState->GetExtendedState();
  return extended != nullptr && extended->GetGameCompleted() ? kST_CompletedGame : kST_Started;
}

CTextPaneGOC* CSaveSlotGOC::TextPane(CStateManager& mgr, TUniqueId id) const { return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(id)); }

ISaveSlot_GameTypeSpecificGOC* CSaveSlotGOC::SaveSlotGTS(CStateManager& mgr) const {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(mSaveSlotGTSId);
  return component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(0x257a5c9a) ? static_cast< ISaveSlot_GameTypeSpecificGOC* >(component) : nullptr;
}

void CSaveSlotGOC::PushAbilities(CStateManager& mgr, bool first, bool second) {
  QueueScriptMsgs(first ? skSE_FirstOn : skSE_FirstOff, mgr);
  QueueScriptMsgs(second ? skSE_SecondOn : skSE_SecondOff, mgr);
}

void CSaveSlotGOC::SetupReboot(CStateManager& mgr) {
  CGameState& gameState = mgr.GameState();
  switch (mSlotType) {
  case kST_CompletedGame:
  case kST_Started:
    CGameState::ContinueWithNewInitialState(gameState, CGameState::SInitialState(CObjectId::Invalid()));
    break;
  case kST_NewGame:
    CGameState::ContinueWithNewInitialState(gameState, CGameState::SInitialState(mStartAreaId));
    gameState.SetSavePointId(mStartAreaId);
    break;
  default:
    break;
  }
  gameState.SystemState().SetCurrentSaveGameSlot(Properties< SLdrSaveSlot >().x18_);
  gameState.GameInstanceState()->QuitGame(NGameInstanceState::EQuitReason(1));
}

COMPONENT_CONSTRUCT(CSaveSlotGOC)
COMPONENT_SIZE(CSaveSlotGOC)
