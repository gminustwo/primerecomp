#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CWaypointTargeting.hpp"
#include "MetroidPrime/Components/CCreaturePositionLogic_WaypointScriptingGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_Waypoint.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// Along the waypoints.
class CCreaturePositionLogic_Waypoint : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_Waypoint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_Waypoint() override;

  TYPEDEF_CLASS(CreaturePositionLogic_Waypoint);

  bool EntityLoaded(CStateManager& mgr, TUniqueId owner) override;
  bool AreaEntitiesLoaded(CStateManager& mgr) override;
  void Update(CStateManager& mgr, float dt) override;
  const rstl::optional_object< CVector3f >& GetDesiredPosition() const override;
  const rstl::optional_object< CVector3f >& GetWaypointPosition() const override;
  void SetDesiredPosition(CStateManager& mgr, const CVector3f& position) override;
  float GetMinimumDistanceFromTarget(const CStateManager& mgr) const override;
  bool IsDesiredPositionValid(const CStateManager& mgr) const override;
  void ResetPosition(CStateManager& mgr) override;
  void Activate(CStateManager& mgr) override;
  void Deactivate(CStateManager& mgr) override;
  void SetInitialLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) override;
  void UpdateLocomotionMode(CStateManager& mgr, CCreatureNavigateBehaviorGOC& behavior) override;
  const SLdrLocomotionModeControl* GetLocomotionModeControl() const override;
  const SLdrCommonPositioningData& GetCommonData() const override;
  const CCreaturePositioningGOC* GetOwner(const CStateManager& mgr) const override;
  CCreaturePositioningGOC* Owner(const CStateManager& mgr) const override;

  void SetWaypoint(CStateManager& mgr, TUniqueId id);
  void ReverseDirection(CStateManager& mgr);
  TUniqueId GetInitialWaypointId(const CStateManager& mgr) const;
  void UpdateDesiredPosition();
  const CCreaturePositionLogic_WaypointScriptingGOC* GetScriptingGOC(const CStateManager& mgr) const;

private:
  const SLdrCreaturePositionLogic_Waypoint& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_Waypoint& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline CCreaturePositioningGOC* FindOwner(const CStateManager& mgr) const {
    return const_cast< CCreaturePositioningGOC* >(
        CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
  }
  inline CCreaturePositionLogic_WaypointScriptingGOC* FindScripting(const CStateManager& mgr) const {
    return const_cast< CCreaturePositionLogic_WaypointScriptingGOC* >(
        CCreaturePositionLogic_WaypointScriptingGOC::CastToConstPtr(
            mgr.GetObjectManager().GetComponentById(mScriptingId)));
  }
  inline TUniqueId FindInitialWaypointId(const CStateManager& mgr) const {
    const CCreaturePositionLogic_WaypointScriptingGOC* const scripting = FindScripting(mgr);
    return scripting ? scripting->GetInitialWaypointId(mgr) : kInvalidUniqueId;
  }
  inline void UpdateWaypoints(CStateManager& mgr) {
    const CTransform4f& xf = FindOwner(mgr)->EntityGOC()->Placement().mTransform;
    mWaypoints.UpdateTargetPoint(mgr);
    mWaypoints.CheckForTargetArrival(mgr, xf);
  }
  inline void FollowWaypoint() {
    if (mWaypoints.GetTargetId() == kInvalidUniqueId) {
      mDesiredPosition.clear();
    } else {
      mDesiredPosition = mWaypoints.GetTargetPoint();
    }
  }

  CWaypointTargeting mWaypoints;
  rstl::optional_object< CVector3f > mDesiredPosition;
  TUniqueId mOwnerId;
  TUniqueId mScriptingId;
};
CHECK_SIZEOF(CCreaturePositionLogic_Waypoint, 0x60);
