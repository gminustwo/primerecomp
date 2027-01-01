#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

class CDataEnumValue;

class CSplineMotionPhaseResponderGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CSplineMotionPhaseResponderGOC);

  CSplineMotionPhaseResponderGOC(SGOComponentInfo& info);
  ~CSplineMotionPhaseResponderGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index, const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

private:
  TUniqueId mSplineMotionId;
};
CHECK_SIZEOF(CSplineMotionPhaseResponderGOC, 0x80);
