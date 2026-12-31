#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

class CDataEnumValue;
class CTimerSequenceGOC;

class CTimerSequencePhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CTimerSequencePhaseResponderGOC);

  CTimerSequencePhaseResponderGOC(SGOComponentInfo& info);
  ~CTimerSequencePhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;
  const CTimerSequenceGOC* GetTimerSequence(const CStateManager& mgr) const;

private:
  TUniqueId mTimerSequenceId;
  bool mExternallyDriven;
};
CHECK_SIZEOF(CTimerSequencePhaseResponderGOC, 0x80);
