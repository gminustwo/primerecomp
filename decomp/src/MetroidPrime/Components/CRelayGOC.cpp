#include "MetroidPrime/Components/CRelayGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelay.hpp"
#include "rstl/reserve_by_doubling.hpp"

// The names are guesses.
static const NScriptMsg::EScriptAction skSA_LayerActivated = {'LACT'};
static const NScriptMsg::EScriptEvent skSE_Relay = {0xb4a0c8c1};
static const NScriptMsg::EScriptLink skSL_Originator = {0xc67940e7};

COMPONENT_CASTS_SOURCE(CRelayGOC, 0x8fe0bfc9)

CRelayGOC::CRelayGOC(SGOComponentInfo& info) : CGameObjectComponent(info), mSent(false) {}

COMPONENT_TYPE_SOURCE(CRelayGOC, 0x8fe0bfc9)

COMPONENT_INTERFACE_SOURCE(CRelayGOC, 0x8fe0bfc9)

void CRelayGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CRelayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x29b6a9f:
    OnAction_Action_SetSenderAsOriginator(mgr, msg);
    break;
  case 0x409781b6:
    OnAction_Action_SetLinkedAsOriginator(mgr, msg);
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
  case 0xd432447e:
    OnAction_Action(mgr, msg);
    break;
  }
}

void CRelayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CRelayGOC::~CRelayGOC() {}

void CRelayGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  ProcessAction(mgr, msg.GetOriginator());
}

void CRelayGOC::OnAction_Action_SetSenderAsOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (const CGameObjectComponent* sender = mgr.GetObjectManager().GetComponentById(msg.GetSender())) {
    ProcessAction(mgr, OriginatorOf(*sender));
  } else {
    ProcessAction(mgr, msg.GetOriginator());
  }
}

void CRelayGOC::OnAction_Action_SetLinkedAsOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  const TUniqueId id =
      FindLinkedObject_if(mgr.GetObjectManager(), skSL_Originator, NGOCUtils::CIsActiveGOCPredicate());
  if (const CEntityGOC* linked = NGOCUtils::GetRepresentativeEntity(id, mgr)) {
    ProcessAction(mgr, NScriptMsg::SOriginator(linked->GetUniqueId(), linked->Placement().mTransform));
  } else {
    ProcessAction(mgr, msg.GetOriginator());
  }
}

void CRelayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if ((mActiveBits & 0x58) != 0x58) {
    mSent = false;
    rstl::deque< NScriptMsg::SOriginator >().swap(mWaiting);
  }
  if (IsReallyActive() && msg.GetAction() == skSA_LayerActivated) {
    while (!mWaiting.empty()) {
      SendRelayEvent(mgr, mWaiting.front());
      mWaiting.pop_front();
    }
  }
}

void CRelayGOC::SendRelayEvent(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if (mSent && Properties< SLdrRelay >().x8_) {
    return;
  }
  QueueScriptMsgs(skSE_Relay, mgr, originator);
  mSent = true;
  if (Properties< SLdrRelay >().x8_) {
    DeactivateWholeObject(*this);
  }
}

NGeneration::EResetResult CRelayGOC::ResetForGeneration(CStateManager& mgr,
                                                        const NGeneration::SGenerateOptions& options) {
  mSent = false;
  while (!mWaiting.empty()) {
    mWaiting.pop_front();
  }
  return NGeneration::EResetResult(0);
}

void CRelayGOC::ProcessAction(CStateManager& mgr, const NScriptMsg::SOriginator& originator) {
  if ((mActiveBits & 0x58) != 0x58) {
    return;
  }
  if ((mActiveBits & 0x20) != 0) {
    SendRelayEvent(mgr, originator);
  } else if (Properties< SLdrRelay >().x9_) {
    rstl::reserve_by_doubling(mWaiting, ulong(long(mWaiting.size())) + 1, 1);
    mWaiting.push_back(originator);
  }
}

COMPONENT_CONSTRUCT(CRelayGOC)
COMPONENT_SIZE(CRelayGOC)
