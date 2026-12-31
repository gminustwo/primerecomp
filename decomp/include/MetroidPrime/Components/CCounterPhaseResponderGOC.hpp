#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

class CCounterPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CCounterPhaseResponderGOC);

  CCounterPhaseResponderGOC(SGOComponentInfo& info);
  ~CCounterPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;
  // It has more virtual functions, not declared yet: SetPhaseER, SetExternallyDrivenER, ResetPhaseER.

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  TUniqueId mCounterId;
};
CHECK_SIZEOF(CCounterPhaseResponderGOC, 0x80);
