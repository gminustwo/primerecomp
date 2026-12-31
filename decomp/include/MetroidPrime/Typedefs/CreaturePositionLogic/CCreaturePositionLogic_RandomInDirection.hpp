#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTargetTracking.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_RandomInDirection.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// Anywhere on one side of the target, most of all right in that direction.
class CCreaturePositionLogic_RandomInDirection : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_RandomInDirection(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_RandomInDirection() override;

  TYPEDEF_CLASS(CreaturePositionLogic_RandomInDirection);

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
  CEntityGOC* EntityGOC(const CStateManager& mgr) const;
  const CPathFindGOC* GetPathFindComponent(const CStateManager& mgr) const;
  const CLineOfSightGOC* GetLineOfSightComponent(const CStateManager& mgr) const;
  bool CacheRequiredComponents(const CStateManager& mgr);
  void UpdatePositionStatus(const CStateManager& mgr);
  void UpdateDesiredPosition(CStateManager& mgr, float dt);
  void FindDesiredPosition(CStateManager& mgr);
  bool RandomPositionInFrontOfTarget(const CStateManager& mgr, CVector3f& position); // false when it found none
  bool GetClosestPositionOnNavMesh(const CStateManager& mgr, CVector3f& position);   // false when there is none
  void SetDesiredPositionInternal(CStateManager& mgr, const CVector3f& position);
  void ClearDesiredPositionInternal(const CStateManager& mgr);
  int CalculateDivision(const CVector3f& position) const; // 0 to 15, from the direction all the way around
  int GetNextDivisionTowardsGoal(int from, int goal) const;
  bool IsPositionValid(const CStateManager& mgr, const CVector3f& position) const;
  bool IsPositionInFrontTarget(const CVector3f& position) const;
  bool IsPositionInRange(const CVector3f& position) const;
  bool PositionHasLOSToTarget(const CStateManager& mgr, const CVector3f& position) const;
  bool PositionHasNavMeshLOSToTarget(const CStateManager& mgr, const CVector3f& position) const;
  bool CanPathToPosition(const CStateManager& mgr, const CVector3f& position) const;

private:
  const SLdrCreaturePositionLogic_RandomInDirection& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_RandomInDirection& >(*mProperties);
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
  inline CLineOfSightGOC* FindLineOfSight(const CStateManager& mgr) const {
    return const_cast< CLineOfSightGOC* >(
        CLineOfSightGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mLineOfSightId)));
  }
  inline CPathFindSearch& FindSearch(const CStateManager& mgr) const { return *FindPathFind(mgr)->GetSearch(); }
  // Whether the search can't go to the target's area.
  inline bool IsTargetOutOfReach(const CPathFindSearch& search) const {
    return search.GetXC85() && !mTracking.IsTargetInSearchArea();
  }
  inline bool CacheComponents(const CStateManager& mgr) {
    const CEntityGOC* const entity = FindOwner(mgr)->EntityGOC();
    mLineOfSightId = entity->GetFirstComponentByComponentType(EGOComponentType(0xb1a9eced)); // CLineOfSightGOC
    bool found = mLineOfSightId != kInvalidUniqueId;
    mPathFindId = entity->GetFirstComponentByComponentType(EGOComponentType(0xd0368513)); // CPathFindGOC
    found &= mPathFindId != kInvalidUniqueId;
    return found;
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
  inline void Restart(const CStateManager& mgr) {
    Clear(mgr);
    mUpdateTimer = 0.f;
    mOrientationTimer = 0.f;
  }
  inline void FollowTarget(CStateManager& mgr) {
    if (mTracking.GetTargetId() == kInvalidUniqueId) {
      return;
    }
    mDivision = CalculateDivision(FindOwner(mgr)->EntityGOC()->Placement().mTranslation);
    if (mDesiredPosition.valid()) {
      mDesiredDivision = CalculateDivision(*mDesiredPosition);
    }
    switch (mStatus) {
    case NCreaturePositionLogic::kPS_None:
    case NCreaturePositionLogic::kPS_NoLineOfSight:
    case NCreaturePositionLogic::kPS_Unknown6:
      FindDesiredPosition(mgr);
      break;
    default:
      break;
    }
  }
  inline bool IsInRange(const CVector3f& position) const {
    const float distanceSquared = (mTracking.GetTargetPosition() - position).MagSquared();
    return GetData().mMinDistance * GetData().mMinDistance <= distanceSquared &&
           distanceSquared <= GetData().mMaxDistance * GetData().mMaxDistance;
  }
  inline bool IsInFront(const CVector3f& position) const;

  CTargetTracking mTracking;
  rstl::optional_object< CVector3f > mDesiredPosition;
  TUniqueId mOwnerId;
  TUniqueId mLineOfSightId;
  TUniqueId mPathFindId;
  float mUpdateTimer;
  float mOrientationTimer;
  int mDivision; // where it is, and where it wants to be
  int mDesiredDivision;
  NCreaturePositionLogic::EPositionStatus mStatus;
};
CHECK_SIZEOF(CCreaturePositionLogic_RandomInDirection, 0xc0);
