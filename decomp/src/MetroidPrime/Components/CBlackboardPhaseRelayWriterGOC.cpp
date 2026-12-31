#include "MetroidPrime/Components/CBlackboardPhaseRelayWriterGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardPhaseRelayWriter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CBlackboardPhaseRelayWriterGOC, 0xbfb2c3ae)

CBlackboardPhaseRelayWriterGOC::CBlackboardPhaseRelayWriterGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mExternallyDriven(kED_No) {}

CBlackboardPhaseRelayWriterGOC::~CBlackboardPhaseRelayWriterGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardPhaseRelayWriterGOC, 0xbfb2c3ae)

void CBlackboardPhaseRelayWriterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x10331d09:
    OnAction_SetPhaseWithoutDriving(mgr, msg, PayloadOf< SLdrPhaseActionPayload >(msg));
    break;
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

void CBlackboardPhaseRelayWriterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardPhaseRelayWriterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardPhaseRelayWriterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (mgr.GetType() != NStateManager::kSMT_Game) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CBlackboardPhaseRelayWriterGOC::OnAction_SetPhaseWithoutDriving(CStateManager& mgr, const CScriptMsg& msg,
                                                                     const SLdrPhaseActionPayload& payload) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->Blackboards().mPhases.SetValue(Properties< SLdrBlackboardPhaseRelayWriter >().x8_,
                                                            NBlackboard::CPhase(AsReal(payload.x8_)));
  }
}

void CBlackboardPhaseRelayWriterGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                              const CDataEnumValue& tag, int index, const TTags& tags) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->Blackboards().mPhases.SetValue(Properties< SLdrBlackboardPhaseRelayWriter >().x8_,
                                                            NBlackboard::CPhase(phase));
  }
}

void CBlackboardPhaseRelayWriterGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven,
                                                         const CDataEnumValue& tag, int index, const TTags& tags) {
  mExternallyDriven = driven;
}

void CBlackboardPhaseRelayWriterGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {}

COMPONENT_CONSTRUCT(CBlackboardPhaseRelayWriterGOC)
COMPONENT_SIZE(CBlackboardPhaseRelayWriterGOC)
