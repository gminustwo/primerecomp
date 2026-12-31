#include "MetroidPrime/Components/CCreaturePositionLogic_WaypointScriptingGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_WaypointScripting.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_Waypoint.hpp"

static const NScriptMsg::EScriptLink skInitialWaypoint = {0x907acd17}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCreaturePositionLogic_WaypointScriptingGOC, 0x2a7e80cc)

CCreaturePositionLogic_WaypointScriptingGOC::CCreaturePositionLogic_WaypointScriptingGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mPositioningId(kInvalidUniqueId) {}

CCreaturePositionLogic_WaypointScriptingGOC::~CCreaturePositionLogic_WaypointScriptingGOC() {}

COMPONENT_TYPE_SOURCE(CCreaturePositionLogic_WaypointScriptingGOC, 0x2a7e80cc)

void CCreaturePositionLogic_WaypointScriptingGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x299dc4fc:
    OnAction_ReverseDirection(mgr, msg);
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
  case 0xb00d1c66:
    OnAction_SetWaypointToOriginator(mgr, msg);
    break;
  }
}

void CCreaturePositionLogic_WaypointScriptingGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreaturePositionLogic_WaypointScriptingGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

void CCreaturePositionLogic_WaypointScriptingGOC::OnAction_ReverseDirection(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    GetLogic(mgr)->ReverseDirection(mgr);
  }
}

void CCreaturePositionLogic_WaypointScriptingGOC::OnAction_SetWaypointToOriginator(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    GetLogic(mgr)->SetWaypoint(mgr, msg.GetOriginator().mId);
  }
}

void CCreaturePositionLogic_WaypointScriptingGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
}

bool CCreaturePositionLogic_WaypointScriptingGOC::CacheRequiredComponents(const CStateManager& mgr) {
  mPositioningId = EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning));
  const bool found = mPositioningId != kInvalidUniqueId;
  return GetLogic(mgr) != nullptr && found;
}

TUniqueId CCreaturePositionLogic_WaypointScriptingGOC::GetInitialWaypointId(const CStateManager& mgr) const {
  return FindLinkedObject_if(mgr.GetObjectManager(), skInitialWaypoint, NEntityUtils::CIsActiveEntityPredicate());
}

const CCreaturePositioningGOC* CCreaturePositionLogic_WaypointScriptingGOC::GetCreaturePositioningGOC(const CStateManager& mgr) const {
  return CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPositioningId));
}

CCreaturePositionLogic_Waypoint* CCreaturePositionLogic_WaypointScriptingGOC::GetLogic(const CStateManager& mgr) const {
  const rstl::vector< rstl::ncrc_ptr< ICreaturePositionLogic > >& logics = GetCreaturePositioningGOC(mgr)->GetPositionLogics();
  const CDataEnumValue& name = Properties< SLdrCreaturePositionLogic_WaypointScripting >().x8_;
  for (int i = 0; i < logics.size(); ++i) {
    if (logics[i]->GetCommonData().mLogicType == name) {
      return static_cast< CCreaturePositionLogic_Waypoint* >(logics[i].get());
    }
  }
  return nullptr;
}

COMPONENT_CONSTRUCT(CCreaturePositionLogic_WaypointScriptingGOC)
COMPONENT_SIZE(CCreaturePositionLogic_WaypointScriptingGOC)
