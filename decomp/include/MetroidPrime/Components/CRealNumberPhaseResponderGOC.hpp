#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

// // Turns the phase into a number, by a curve, and sends it on.
class CRealNumberPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CRealNumberPhaseResponderGOC);

  CRealNumberPhaseResponderGOC(SGOComponentInfo& info);
  ~CRealNumberPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  bool mExternallyDriven;
};
CHECK_SIZEOF(CRealNumberPhaseResponderGOC, 0x80);
