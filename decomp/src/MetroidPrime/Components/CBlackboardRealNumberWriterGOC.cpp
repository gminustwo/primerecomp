#include "MetroidPrime/Components/CBlackboardRealNumberWriterGOC.hpp"

#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBlackboardRealNumberWriter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"

COMPONENT_CASTS_SOURCE(CBlackboardRealNumberWriterGOC, 0x12a1d49f)

CBlackboardRealNumberWriterGOC::CBlackboardRealNumberWriterGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CBlackboardRealNumberWriterGOC::~CBlackboardRealNumberWriterGOC() {}

COMPONENT_TYPE_SOURCE(CBlackboardRealNumberWriterGOC, 0x12a1d49f)

COMPONENT_INTERFACE_SOURCE(CBlackboardRealNumberWriterGOC, 0x12a1d49f)

void CBlackboardRealNumberWriterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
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
  case 0xf053217c:
    OnAction_SetValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  }
}

void CBlackboardRealNumberWriterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardRealNumberWriterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CBlackboardRealNumberWriterGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (mgr.GetType() != NStateManager::kSMT_Game) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

void CBlackboardRealNumberWriterGOC::OnAction_SetValue(CStateManager& mgr, const CScriptMsg& msg,
                                                       const SLdrRealActionPayload& payload) {
  if (IsReallyActive()) {
    mgr.GameInstanceState()->Blackboards().mRealNumbers.SetValue(Properties< SLdrBlackboardRealNumberWriter >().x8_,
                                                                 payload.mValue);
  }
}

COMPONENT_CONSTRUCT(CBlackboardRealNumberWriterGOC)
COMPONENT_SIZE(CBlackboardRealNumberWriterGOC)
