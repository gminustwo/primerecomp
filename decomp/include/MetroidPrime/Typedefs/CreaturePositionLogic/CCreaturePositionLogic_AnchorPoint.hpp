#pragma once

#include "Collision/COBBox.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTargetTracking.hpp"
#include "MetroidPrime/Components/CAnchorPointGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_AnchorPoint.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// Anywhere in the box of the anchor point that sees the target.
class CCreaturePositionLogic_AnchorPoint : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_AnchorPoint(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_AnchorPoint() override;

  TYPEDEF_CLASS(CreaturePositionLogic_AnchorPoint);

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
  const CAnchorPointGOC* GetAnchorPointGOC(const CStateManager& mgr) const;
  bool CacheRequiredComponents(const CStateManager& mgr);
  void UpdatePositionStatus(const CStateManager& mgr);
  void UpdateDesiredPosition(const CStateManager& mgr);
  void FindDesiredPosition(const CStateManager& mgr);
  bool GetClosestPositionOnNavMesh(const CStateManager& mgr, CVector3f& position); // false when there is none
  bool IsPositionValid(const CStateManager& mgr, const CVector3f& position) const;
  bool PositionHasLOSToTarget(const CStateManager& mgr, const CVector3f& position) const;

private:
  const SLdrCreaturePositionLogic_AnchorPoint& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_AnchorPoint& >(*mProperties);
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
  inline const CAnchorPointGOC* FindAnchorPoint(const CStateManager& mgr) const {
    return CAnchorPointGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(FindOwner(mgr)->GetAnchorPointId()));
  }
  inline bool CacheComponents(const CStateManager& mgr) {
    const CEntityGOC* const entity = FindOwner(mgr)->EntityGOC();
    mLineOfSightId = entity->GetFirstComponentByComponentType(EGOComponentType(0xb1a9eced)); // CLineOfSightGOC
    bool found = mLineOfSightId != kInvalidUniqueId;
    mPathFindId = entity->GetFirstComponentByComponentType(EGOComponentType(0xd0368513)); // CPathFindGOC
    found &= mPathFindId != kInvalidUniqueId;
    return found;
  }
  inline bool FindClosestPosition(const CStateManager& mgr, CVector3f& position) const {
    const CPathFindSearch* const search = FindPathFind(mgr)->GetSearch();
    return search->FindClosestReachablePoint(FindOwner(mgr)->EntityGOC()->Placement().mTranslation, position) ==
           kPSR_Success;
  }
  inline bool IsValid(const CStateManager& mgr, const CVector3f& position) const {
    if (!mBox.PointInside(position)) {
      return false;
    }
    const CCreaturePositioningGOC* const owner = FindOwner(mgr);
    return !owner->IsPositionReserved(mgr, position, owner->GetProperties().mCollisionRadius) &&
           PositionHasLOSToTarget(mgr, position);
  }
  inline void FindIfNeeded(const CStateManager& mgr) {
    if (mStatus == NCreaturePositionLogic::kPS_None || mStatus == NCreaturePositionLogic::kPS_NoLineOfSight) {
      FindDesiredPosition(mgr);
    }
  }
  inline void Clear() {
    mDesiredPosition.clear();
    mUpdateTimer = 0.f;
  }

  COBBox mBox;
  CTargetTracking mTracking;
  rstl::optional_object< CVector3f > mDesiredPosition;
  rstl::optional_object< CVector3f > mPositionInBox;
  TUniqueId mOwnerId;
  TUniqueId mLineOfSightId;
  TUniqueId mPathFindId;
  TUniqueId xfc_; // unknown
  float mUpdateTimer;
  NCreaturePositionLogic::EPositionStatus mStatus;
};
CHECK_SIZEOF(CCreaturePositionLogic_AnchorPoint, 0x108);
