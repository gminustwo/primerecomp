#include "MetroidPrime/Components/CSaveSlotMPTGOC.hpp"

#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CTrilogyUtilMPT.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NExtendedGameState.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

COMPONENT_CASTS_SOURCE(CSaveSlotMPTGOC, 0x983b318f)

CSaveSlotMPTGOC::CSaveSlotMPTGOC(SGOComponentInfo& info)
: ISaveSlot_GameTypeSpecificGOC(info)
, mGameCounter(kInvalidUniqueId)
, mDifficultyCounter(kInvalidUniqueId)
, mDifficultyCompletedCounter(kInvalidUniqueId)
, mTankCounter(kInvalidUniqueId)
, mHoursCounter(kInvalidUniqueId)
, mMinutesCounter(kInvalidUniqueId)
, mPercentageCounter(kInvalidUniqueId)
, mSuitCounter(kInvalidUniqueId) {}

COMPONENT_TYPE_SOURCE(CSaveSlotMPTGOC, 0x983b318f)

void CSaveSlotMPTGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CSaveSlotMPTGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CSaveSlotMPTGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

COMPONENT_CONSTRUCT(CSaveSlotMPTGOC)
COMPONENT_SIZE(CSaveSlotMPTGOC)

CSaveSlotMPTGOC::~CSaveSlotMPTGOC() {}

void CSaveSlotMPTGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  static const EComponentInterfaceType skCounterInterface = EComponentInterfaceType(0xa7db53c1);
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  const CStateManagerObject& objects = mgr.ObjectManager();
  mGameCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xde9af2a0}, skCounterInterface);
  mDifficultyCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0x56cfed65}, skCounterInterface);
  mDifficultyCompletedCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xa7401eb5}, skCounterInterface);
  mTankCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xd4f98333}, skCounterInterface);
  mHoursCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0x5cf8d5cf}, skCounterInterface);
  mMinutesCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xdf5081e9}, skCounterInterface);
  mPercentageCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xa4f05394}, skCounterInterface);
  mSuitCounter = FindLinkedComponent(objects, NScriptMsg::EScriptLink{0xee81720e}, skCounterInterface);
}

CCounterGOC* CSaveSlotMPTGOC::Counter(CStateManager& mgr, TUniqueId id) const {
  return CCounterGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
}

static inline int GetEntry(const NExtendedGameState::CDataModelDictionary& entries,
                           CTrilogyUtilMPT::EFrontEndDataEntry entry) {
  return entries.GetInt(CTrilogyUtilMPT::GetFrontEndDataEntryKey(entry));
}

// Without a game: what a new one of the first has.
void CSaveSlotMPTGOC::UpdateSaveInfo(CStateManager& mgr, const CGameState* gameState) {
  int game = 1;
  int difficulty = 0;
  int difficultyCompleted = 0;
  int tanks = 0;
  int hours = 0;
  int minutes = 0;
  int percentage = 0;
  int suit = 1;
  if (gameState != nullptr && gameState->GetExtendedState() != nullptr) {
    const double seconds = gameState->GetTotalPlayTime();
    const NExtendedGameState::CDataModelDictionary& entries = gameState->GetExtendedState()->GetDataModelDictionary();
    game = GetEntry(entries, CTrilogyUtilMPT::kFDE_Game);
    difficulty = GetEntry(entries, CTrilogyUtilMPT::kFDE_Difficulty);
    difficultyCompleted = GetEntry(entries, CTrilogyUtilMPT::kFDE_DifficultyCompleted);
    const int allMinutes = int(seconds / 60.0);
    hours = allMinutes / 60;
    minutes = allMinutes % 60;
    tanks = GetEntry(entries, CTrilogyUtilMPT::kFDE_TankCount);
    percentage = GetEntry(entries, CTrilogyUtilMPT::kFDE_CompletionPercentage);
    suit = GetEntry(entries, CTrilogyUtilMPT::kFDE_SamusSuit);
  }

  const NScriptMsg::SOriginator originator(GetUniqueId());
  if (CCounterGOC* const counter = Counter(mgr, mGameCounter)) {
    counter->SetCount(mgr, game, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mDifficultyCounter)) {
    counter->SetCount(mgr, difficulty, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mDifficultyCompletedCounter)) {
    counter->SetCount(mgr, difficultyCompleted, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mTankCounter)) {
    counter->SetCount(mgr, tanks, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mHoursCounter)) {
    counter->SetCount(mgr, hours, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mMinutesCounter)) {
    counter->SetCount(mgr, minutes, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mPercentageCounter)) {
    counter->SetCount(mgr, percentage, originator, CCounterGOC::kQVOC_No);
  }
  if (CCounterGOC* const counter = Counter(mgr, mSuitCounter)) {
    counter->SetCount(mgr, suit, originator, CCounterGOC::kQVOC_No);
  }
}
