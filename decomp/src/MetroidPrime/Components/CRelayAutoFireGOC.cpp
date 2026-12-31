#include "MetroidPrime/Components/CRelayAutoFireGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"

static const NScriptMsg::EScriptEvent skSE_Relay = {0x9a06ae6f}; // the name is a guess

COMPONENT_CASTS_SOURCE(CRelayAutoFireGOC, 0x7f6d1cba)

CRelayAutoFireGOC::CRelayAutoFireGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mOriginator(kInvalidUniqueId)
, mSent(false) {}

COMPONENT_TYPE_SOURCE(CRelayAutoFireGOC, 0x7f6d1cba)

COMPONENT_INTERFACE_SOURCE(CRelayAutoFireGOC, 0x7f6d1cba)

void CRelayAutoFireGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CRelayAutoFireGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayAutoFireGOC::~CRelayAutoFireGOC() {}

void CRelayAutoFireGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  mOriginator = NScriptMsg::SOriginator(info.x4_);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      CGameArea::TManagerCallback(this, &CRelayAutoFireGOC::AreaLoadedCallback));
}

void CRelayAutoFireGOC::AreaLoadedCallback(CStateManager& mgr) {
  Relay(mgr);
}

void CRelayAutoFireGOC::Relay(CStateManager& mgr) {
  if (IsReallyActive() && !mSent) {
    mSent = true;
    if (mOriginator.mId == kInvalidUniqueId) {
      QueueScriptMsgs(skSE_Relay, mgr);
    } else {
      QueueScriptMsgs(skSE_Relay, mgr, mOriginator);
    }
    mgr.ObjectManager().DeleteComponentRequest(GetUniqueId());
  }
}

void CRelayAutoFireGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mOriginator = msg.GetOriginator();
  Relay(mgr);
}

COMPONENT_CONSTRUCT(CRelayAutoFireGOC)
COMPONENT_SIZE(CRelayAutoFireGOC)
