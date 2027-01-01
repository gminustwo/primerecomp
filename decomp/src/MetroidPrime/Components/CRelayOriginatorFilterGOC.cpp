#include "MetroidPrime/Components/CRelayOriginatorFilterGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRelayOriginatorFilter.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_Passed = {0x8a868697};
static const NScriptMsg::EScriptEvent skSE_Failed = {0x54dfd1e9};
static const NScriptMsg::EScriptLink skSL_Wanted = {0x2ca9ba24};

COMPONENT_CASTS_SOURCE(CRelayOriginatorFilterGOC, 0x5959db91)

CRelayOriginatorFilterGOC::CRelayOriginatorFilterGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRelayOriginatorFilterGOC::~CRelayOriginatorFilterGOC() {}

COMPONENT_TYPE_SOURCE(CRelayOriginatorFilterGOC, 0x5959db91)

COMPONENT_INTERFACE_SOURCE(CRelayOriginatorFilterGOC, 0x5959db91)

void CRelayOriginatorFilterGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x892b2e8c:
    OnAction_Action(mgr, msg);
    break;
  }
}

void CRelayOriginatorFilterGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CRelayOriginatorFilterGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

inline bool CRelayOriginatorFilterGOC::IsLinkedTo(const CStateManager& mgr, const CEntityGOC& entity) const {
  for (SScriptLinkList::const_iterator it = GetLinks().begin(), end = GetLinks().end(); it != end; ++it) {
    if (it->mLink == skSL_Wanted) {
      const CEntityGOC* linked = NGOCUtils::GetRepresentativeEntity(it->mTarget.mUniqueId, mgr);
      if (linked != nullptr && linked->GetUniqueId() == entity.GetUniqueId()) {
        return true;
      }
    }
  }
  return false;
}

void CRelayOriginatorFilterGOC::OnAction_Action(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const CGameObjectComponent* originator = mgr.GetObjectManager().GetComponentById(msg.GetOriginator().mId);
  if (originator == nullptr || originator->EntityGOC() == nullptr) {
    return;
  }
  const CEntityGOC& entity = *originator->EntityGOC();
  const SLdrObjectTypeFilter& filter = Properties< SLdrRelayOriginatorFilter >().mObjectTypeFilter;
  const bool passed = IsLinkedTo(mgr, entity) || NGOCUtils::ObjectPassesFilter(mgr, entity, filter);
  QueueScriptMsgs(passed ? skSE_Passed : skSE_Failed, mgr, msg.GetOriginator());
}

COMPONENT_CONSTRUCT(CRelayOriginatorFilterGOC)
COMPONENT_SIZE(CRelayOriginatorFilterGOC)
