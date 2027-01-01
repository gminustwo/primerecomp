#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTargetTracking.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_MoveToTarget.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// At a distance from the target.
class CCreaturePositionLogic_MoveToTarget : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_MoveToTarget(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_MoveToTarget() override;

  TYPEDEF_CLASS(CreaturePositionLogic_MoveToTarget);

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

  const CEntityGOC* GetEntityGOC(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindComponent(const CStateManager& mgr) const;
  bool CacheRequiredComponents(const CStateManager& mgr);
  void UpdatePositionStatus(const CStateManager& mgr);
  void UpdateDesiredPosition(CStateManager& mgr);
  void FindOrUpdateDesiredPosition(CStateManager& mgr);
  bool IsPositionValid(const CStateManager& mgr, const CVector3f& position) const;
  bool PositionHasNavMeshLOSToTarget(const CStateManager& mgr, const CVector3f& position) const;
  void ClearDesiredPosition(const CStateManager& mgr);

private:
  const SLdrCreaturePositionLogic_MoveToTarget& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_MoveToTarget& >(*mProperties);
  }

  // The game inlines these; the names are guesses.
  inline CCreaturePositioningGOC* FindOwner(const CStateManager& mgr) const {
    return const_cast< CCreaturePositioningGOC* >(
        CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
  }
  inline CPathFindGOC* FindPathFind(const CStateManager& mgr) const {
    return const_cast< CPathFindGOC* >(
        CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId)));
  }
  inline CPathFindSearch& FindSearch(const CStateManager& mgr) const { return *FindPathFind(mgr)->GetSearch(); }
  // Whether the search can't go to the target's area.
  inline bool IsTargetOutOfReach(const CPathFindSearch& search) const {
    return search.GetXC85() && !mTracking.IsTargetInSearchArea();
  }
  inline bool CacheComponents(const CStateManager& mgr) {
    mPathFindId =
        FindOwner(mgr)->EntityGOC()->GetFirstComponentByComponentType(EGOComponentType(0xd0368513)); // CPathFindGOC
    return mPathFindId != kInvalidUniqueId;
  }
  inline void UpdateStatus(const CStateManager& mgr) {
    mStatus = !mDesiredPosition.valid() || IsTargetOutOfReach(FindSearch(mgr)) ? NCreaturePositionLogic::kPS_None
              : FindOwner(mgr)->GetTimeAtPosition() > 0.f                      ? NCreaturePositionLogic::kPS_AtPosition
                                                                               : NCreaturePositionLogic::kPS_Away;
  }
  inline void FollowTarget(CStateManager& mgr) {
    switch (mStatus) {
    case NCreaturePositionLogic::kPS_None:
    case NCreaturePositionLogic::kPS_Away:
    case NCreaturePositionLogic::kPS_AtPosition:
      FindOrUpdateDesiredPosition(mgr);
      break;
    default:
      break;
    }
  }
  inline bool IsValid(const CStateManager& mgr, const CVector3f& position) const {
    const CCreaturePositioningGOC* const owner = FindOwner(mgr);
    return !owner->IsPositionReserved(mgr, position,
                                      GetData().mReservePosition ? GetData().mReservedRadius
                                                                 : owner->GetProperties().mCollisionRadius) &&
           (!GetData().mNeedsNavMeshLineOfSight || PositionHasNavMeshLOSToTarget(mgr, position));
  }
  inline void Set(const CStateManager& mgr, const CVector3f& position) {
    if (GetData().mReservePosition) {
      CCreaturePositioningGOC* const owner = FindOwner(mgr);
      if (mDesiredPosition.valid()) {
        owner->FreePosition(mgr, *mDesiredPosition);
      }
      owner->ReservePosition(mgr, position, GetData().mReservedRadius);
    }
    mDesiredPosition = position;
  }
  inline void Clear(const CStateManager& mgr) {
    if (GetData().mReservePosition && mDesiredPosition.valid()) {
      FindOwner(mgr)->FreePosition(mgr, *mDesiredPosition);
    }
    mDesiredPosition.clear();
  }

  CTargetTracking mTracking;
  rstl::optional_object< CVector3f > mDesiredPosition;
  TUniqueId mOwnerId;
  TUniqueId mPathFindId;
  NCreaturePositionLogic::EPositionStatus mStatus;
};
CHECK_SIZEOF(CCreaturePositionLogic_MoveToTarget, 0xb0);
