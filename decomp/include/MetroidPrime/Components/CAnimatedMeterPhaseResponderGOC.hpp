#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

class CAnimatedMeterPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CAnimatedMeterPhaseResponderGOC);

  CAnimatedMeterPhaseResponderGOC(SGOComponentInfo& info);
  ~CAnimatedMeterPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  // It has more virtual functions, not declared yet: SetPhaseER, SetExternallyDrivenER, ResetPhaseER.

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  TUniqueId mMeterId;
};
CHECK_SIZEOF(CAnimatedMeterPhaseResponderGOC, 0x80);
