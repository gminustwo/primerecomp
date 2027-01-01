#include "MetroidPrime/Components/CDistanceCompareGroupGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDistanceCompareGOC.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skMemberLink = {0xa388ccf8};
static const NScriptMsg::EScriptEvent skSE_NoneFound = {0xc6c39ee1};

COMPONENT_CASTS_SOURCE(CDistanceCompareGroupGOC, 0x9f61cd7f)

CDistanceCompareGroupGOC::CDistanceCompareGroupGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

CDistanceCompareGroupGOC::~CDistanceCompareGroupGOC() {}

COMPONENT_TYPE_SOURCE(CDistanceCompareGroupGOC, 0x9f61cd7f)

COMPONENT_INTERFACE_SOURCE(CDistanceCompareGroupGOC, 0x9f61cd7f)

void CDistanceCompareGroupGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x19ea74a5:
    OnAction_QueryFarthest(mgr, msg);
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
  case 0xc659cce6:
    OnAction_QueryClosest(mgr, msg);
    break;
  }
}

void CDistanceCompareGroupGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CDistanceCompareGroupGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {}

void CDistanceCompareGroupGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CDistanceCompareGroupGOC::OnAction_QueryClosest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    static const NGOCUtils::CIsActiveGOCPredicate skIsActive;
    CDistanceCompareGOC* found = nullptr;
    float distance = __FLT_MAX__;
    for (const TUniqueId& id : LinkedComponentRange(mgr.GetObjectManager(), skMemberLink,
                                                    EComponentInterfaceType(0x46033f8d), &skIsActive)) {
      CDistanceCompareGOC* member = CDistanceCompareGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
      if (member != nullptr && member->GetDistanceSquared() < distance) {
        found = member;
        distance = member->GetDistanceSquared();
      }
    }
    if (found != nullptr) {
      found->SendGroupComparisonMessage(mgr, NDistanceCompareGOC::kGCR_Closest);
    } else {
      QueueScriptMsgs(skSE_NoneFound, mgr);
    }
  }
}

void CDistanceCompareGroupGOC::OnAction_QueryFarthest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    static const NGOCUtils::CIsActiveGOCPredicate skIsActive;
    CDistanceCompareGOC* found = nullptr;
    float distance = 0.f;
    for (const TUniqueId& id : LinkedComponentRange(mgr.GetObjectManager(), skMemberLink,
                                                    EComponentInterfaceType(0x46033f8d), &skIsActive)) {
      CDistanceCompareGOC* member = const_cast< CDistanceCompareGOC* >(
          CDistanceCompareGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(id)));
      if (member != nullptr && member->GetDistanceSquared() > distance) {
        found = member;
        distance = member->GetDistanceSquared();
      }
    }
    if (found != nullptr) {
      found->SendGroupComparisonMessage(mgr, NDistanceCompareGOC::kGCR_Farthest);
    } else {
      QueueScriptMsgs(skSE_NoneFound, mgr);
    }
  }
}

COMPONENT_CONSTRUCT(CDistanceCompareGroupGOC)
COMPONENT_SIZE(CDistanceCompareGroupGOC)
