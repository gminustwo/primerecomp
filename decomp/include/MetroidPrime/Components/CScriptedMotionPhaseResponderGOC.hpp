#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

class CDataEnumValue;
class CScriptedMotionGOC;

class CScriptedMotionPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CScriptedMotionPhaseResponderGOC);

  CScriptedMotionPhaseResponderGOC(SGOComponentInfo& info);
  ~CScriptedMotionPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) override;
  CScriptedMotionGOC* ScriptedMotionGOC(CStateManager& mgr);
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;
};
CHECK_SIZEOF(CScriptedMotionPhaseResponderGOC, 0x40);
