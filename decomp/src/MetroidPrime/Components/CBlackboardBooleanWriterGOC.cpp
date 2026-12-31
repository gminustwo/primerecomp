#include "MetroidPrime/Components/CBlackboardBooleanWriterGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardBooleanWriter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CBlackboardBooleanWriterGOC, 0xc8a56ecc)

CBlackboardBooleanWriterGOC::CBlackboardBooleanWriterGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CBlackboardBooleanWriterGOC::~CBlackboardBooleanWriterGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardBooleanWriterGOC, 0xc8a56ecc)

COMPONENT_INTERFACE_SOURCE(CBlackboardBooleanWriterGOC, 0xc8a56ecc)

void CBlackboardBooleanWriterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x145cdcd2:
    OnAction_SetState(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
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

void CBlackboardBooleanWriterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardBooleanWriterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardBooleanWriterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (mgr.GetType() != NStateManager::kSMT_Game) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CBlackboardBooleanWriterGOC::OnAction_SetState(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrBoolActionPayload& payload) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->Blackboards().mBooleans.SetValue(Properties< SLdrBlackboardBooleanWriter >().x8_,
                                                              payload.x8_);
  }
}

COMPONENT_CONSTRUCT(CBlackboardBooleanWriterGOC)
COMPONENT_SIZE(CBlackboardBooleanWriterGOC)
