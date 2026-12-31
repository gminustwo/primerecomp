#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IPhaseResponderGOC.hpp"
#include "types.h"

struct SLdrPhaseActionPayload;

class CBlackboardPhaseRelayWriterGOC : public IPhaseResponderGOC {
public:
  COMPONENT_CASTS(CBlackboardPhaseRelayWriterGOC);

  CBlackboardPhaseRelayWriterGOC(SGOComponentInfo& info);
  ~CBlackboardPhaseRelayWriterGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator, const CDataEnumValue& tag,
                int index, const TTags& tags) override;
  void SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag, int index,
                           const TTags& tags) override;
  void ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) override;

  void OnAction_SetPhaseWithoutDriving(CStateManager& mgr, const CScriptMsg& msg, const SLdrPhaseActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

private:
  EExternallyDriven mExternallyDriven;
};
CHECK_SIZEOF(CBlackboardPhaseRelayWriterGOC, 0x80);
