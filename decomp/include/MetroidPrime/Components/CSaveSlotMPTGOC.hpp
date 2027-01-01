#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ISaveSlot_GameTypeSpecificGOC.hpp"
#include "types.h"

class CCounterGOC;
class CGameState;

// Shows what a saved game has reached. The names of the fields are guesses.
class CSaveSlotMPTGOC : public ISaveSlot_GameTypeSpecificGOC {
public:
  COMPONENT_CASTS(CSaveSlotMPTGOC);

  CSaveSlotMPTGOC(SGOComponentInfo& info);
  ~CSaveSlotMPTGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void UpdateSaveInfo(CStateManager& mgr, const CGameState* gameState) override;
  CCounterGOC* Counter(CStateManager& mgr, TUniqueId id) const;

private:
  TUniqueId mGameCounter;
  TUniqueId mDifficultyCounter;
  TUniqueId mDifficultyCompletedCounter;
  TUniqueId mTankCounter;
  TUniqueId mHoursCounter;
  TUniqueId mMinutesCounter;
  TUniqueId mPercentageCounter;
  TUniqueId mSuitCounter;
};
CHECK_SIZEOF(CSaveSlotMPTGOC, 0x80);
