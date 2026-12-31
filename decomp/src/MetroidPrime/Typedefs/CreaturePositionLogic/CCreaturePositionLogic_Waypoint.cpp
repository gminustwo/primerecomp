#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_Waypoint.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"

CCreaturePositionLogic_Waypoint::CCreaturePositionLogic_Waypoint(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties)
, mWaypoints(GetData().mArrivalDistance, CWaypointTargeting::kEP_Stop, CWaypointTargeting::kNW_Yes)
, mOwnerId(kInvalidUniqueId)
, mScriptingId(kInvalidUniqueId) {}

CCreaturePositionLogic_Waypoint::~CCreaturePositionLogic_Waypoint() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_Waypoint, 0xedaaa59f)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_Waypoint, CreaturePositionLogic)

bool CCreaturePositionLogic_Waypoint::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  mScriptingId = FindOwner(mgr)->EntityGOC()->GetFirstComponentByComponentType(
      EGOComponentType(0x2a7e80cc)); // CCreaturePositionLogic_WaypointScriptingGOC
  return true;
}

bool CCreaturePositionLogic_Waypoint::AreaEntitiesLoaded(CStateManager& mgr) {
  const CGameObjectComponent* const owner = mgr.GetObjectManager().GetComponentById(mOwnerId);
  const TUniqueId entity = owner ? owner->GetEntityUniqueId() : kInvalidUniqueId;
  mWaypoints.Configure(entity, FindInitialWaypointId(mgr),
                       CWaypointTargeting::EIgnoreHeightOffsetForArrival(GetData().mIgnoreHeight));
  UpdateWaypoints(mgr);
  return true;
}

void CCreaturePositionLogic_Waypoint::Update(CStateManager& mgr, float dt) {
  UpdateWaypoints(mgr);
  if (mWaypoints.HasArrived()) {
    mWaypoints.ClearArrived();
  }
  FollowWaypoint();
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_Waypoint::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_Waypoint::GetWaypointPosition() const {
  return mDesiredPosition;
}

void CCreaturePositionLogic_Waypoint::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {}

float CCreaturePositionLogic_Waypoint::GetMinimumDistanceFromTarget(const CStateManager& mgr) const { return 0.f; }

bool CCreaturePositionLogic_Waypoint::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid();
}

void CCreaturePositionLogic_Waypoint::ResetPosition(CStateManager& mgr) {
  mWaypoints.Reset();
  UpdateWaypoints(mgr);
  FollowWaypoint();
}

void CCreaturePositionLogic_Waypoint::Activate(CStateManager& mgr) {
  mWaypoints.Reset();
  UpdateWaypoints(mgr);
  FollowWaypoint();
}

void CCreaturePositionLogic_Waypoint::Deactivate(CStateManager& mgr) {}

void CCreaturePositionLogic_Waypoint::SetInitialLocomotionMode(CStateManager& mgr,
                                                               CCreatureNavigateBehaviorGOC& behavior) {
  NCreaturePositionLogic::SetInitialLocomotionMode(mgr, behavior);
  behavior.SetOrientationTarget(mWaypoints.GetTargetId());
}

void CCreaturePositionLogic_Waypoint::UpdateLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) {
  behavior.SetOrientationTarget(mWaypoints.GetTargetId());
}

const SLdrLocomotionModeControl* CCreaturePositionLogic_Waypoint::GetLocomotionModeControl() const { return nullptr; }

const SLdrCommonPositioningData& CCreaturePositionLogic_Waypoint::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_Waypoint::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_Waypoint::Owner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

TUniqueId CCreaturePositionLogic_Waypoint::GetInitialWaypointId(const CStateManager& mgr) const {
  return FindInitialWaypointId(mgr);
}

void CCreaturePositionLogic_Waypoint::UpdateDesiredPosition() { FollowWaypoint(); }

void CCreaturePositionLogic_Waypoint::SetWaypoint(CStateManager& mgr, TUniqueId id) {
  mWaypoints.SetTarget(id);
  UpdateWaypoints(mgr);
  FollowWaypoint();
}

void CCreaturePositionLogic_Waypoint::ReverseDirection(CStateManager& mgr) {
  mWaypoints.ReverseDirection(mgr);
  UpdateWaypoints(mgr);
  FollowWaypoint();
}

const CCreaturePositionLogic_WaypointScriptingGOC*
CCreaturePositionLogic_Waypoint::GetScriptingGOC(const CStateManager& mgr) const {
  return FindScripting(mgr);
}
