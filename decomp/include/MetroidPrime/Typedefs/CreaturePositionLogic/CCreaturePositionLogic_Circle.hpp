#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositionLogic_Circle.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/ICreaturePositionLogic.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"
#include "rstl/optional_object.hpp"

// Around the target, or around the anchor point when there is one.
class CCreaturePositionLogic_Circle : public ICreaturePositionLogic {
public:
  CCreaturePositionLogic_Circle(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCreaturePositionLogic_Circle() override;

  TYPEDEF_CLASS(CreaturePositionLogic_Circle);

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
  const CCreatureTargetingGOC* GetTargetingComponent(const CStateManager& mgr) const;
  const CCreatureNavigateBehaviorGOC* GetNavigationComponent(const CStateManager& mgr) const;
  const CEntityGOC*
  GetReferenceEntity(const CStateManager& mgr) const; // what it goes around; null when there is nothing
  const CVector3f& GetEntityPosition(const CStateManager& mgr) const;
  bool CacheRequiredComponents(const CStateManager& mgr);
  void ResetTimers(const CStateManager& mgr);
  void UpdatePositionStatus(const CStateManager& mgr);
  void UpdateWaypointPosition(const CStateManager& mgr, float dt);
  void UpdateDesiredPosition(const CStateManager& mgr, float dt);
  bool IsPositionInRange(const CStateManager& mgr, const CVector3f& position) const;
  bool HasReachedWaypoint(const CStateManager& mgr, const CVector3f& waypoint) const;
  CRelAngle GetAngleToWaypoint() const;
  void FlipDirection();
  bool GetClosestPositionOnNavMesh(const CStateManager& mgr, CVector3f& position); // false when there is none

private:
  const SLdrCreaturePositionLogic_Circle& GetData() const {
    return static_cast< const SLdrCreaturePositionLogic_Circle& >(*mProperties);
  }

  enum EDirection { kD_Negative, kD_Positive }; // the way the angle around the target grows; the names are guesses

  // The game inlines these; the names are guesses.
  inline CCreaturePositioningGOC* FindOwner(const CStateManager& mgr) const {
    return const_cast< CCreaturePositioningGOC* >(
        CCreaturePositioningGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mOwnerId)));
  }
  inline CPathFindGOC* FindPathFind(const CStateManager& mgr) const {
    return const_cast< CPathFindGOC* >(
        CPathFindGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPathFindId)));
  }
  inline CCreatureTargetingGOC* FindTargeting(const CStateManager& mgr) const {
    return const_cast< CCreatureTargetingGOC* >(
        CCreatureTargetingGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mTargetingId)));
  }
  inline CCreatureNavigateBehaviorGOC* FindNavigation(const CStateManager& mgr) const {
    return const_cast< CCreatureNavigateBehaviorGOC* >(
        CCreatureNavigateBehaviorGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mNavigationId)));
  }
  inline const CEntityGOC* FindReferenceEntity(const CStateManager& mgr) const {
    const TUniqueId anchor = FindOwner(mgr)->GetAnchorPointId();
    if (anchor == kInvalidUniqueId) {
      return FindTargeting(mgr)->GetTargetEntityGOC(mgr);
    }
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(anchor);
    return component != nullptr ? component->EntityGOC() : nullptr;
  }
  inline void StartTimers(const CStateManager& mgr) {
    CRandom16& random = FindOwner(mgr)->EntityGOC()->GetArea()->Random();
    mMoveTimer = random.RangeF(GetData().mMoveTime.mMin, GetData().mMoveTime.mMax);
    mPauseTimer = random.RangeF(GetData().mPauseTime.mMin, GetData().mPauseTime.mMax);
    mFlipDirectionTimer = random.RangeF(GetData().mFlipDirectionTime.mMin, GetData().mFlipDirectionTime.mMax);
  }
  inline bool IsAtWaypoint(const CStateManager& mgr, const CVector3f& waypoint) const {
    return (FindOwner(mgr)->EntityGOC()->Placement().mTranslation - waypoint).MagSquared() <=
           GetData().mArrivalDistance * GetData().mArrivalDistance;
  }
  inline CRelAngle AngleToWaypoint() const {
    return CRelAngle::FromDegrees(mDirection == kD_Positive ? 22.5f : -22.5f);
  }
  inline void Flip() { mDirection = mDirection == kD_Negative ? kD_Positive : kD_Negative; }
  static inline CVector3f Turned(const CVector3f& center, const CVector3f& offset, const CRelAngle& angle) {
    CTransform4f xf = CTransform4f::RotateY(angle);
    xf.SetTranslation(center);
    return xf * offset;
  }

  rstl::optional_object< CVector3f > mWaypointPosition;
  rstl::optional_object< CVector3f > mDesiredPosition;
  TUniqueId mOwnerId;
  TUniqueId mPathFindId;
  TUniqueId mTargetingId;
  TUniqueId mNavigationId;
  NCreaturePositionLogic::EPositionStatus mStatus;
  EDirection mDirection;
  float mMinDistance;
  float mMaxDistance;
  float mDistance;
  float mMoveTimer;
  float mPauseTimer;
  float mFlipDirectionTimer;
};
CHECK_SIZEOF(CCreaturePositionLogic_Circle, 0x68);
