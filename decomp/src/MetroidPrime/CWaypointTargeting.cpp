#include "MetroidPrime/CWaypointTargeting.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Components/CCreatureScriptedAnimationBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureScriptedJumpBehaviorGOC.hpp"
#include "MetroidPrime/Components/CScriptedAnimationDataGOC.hpp"
#include "MetroidPrime/Components/CScriptedJumpDataGOC.hpp"
#include "MetroidPrime/Components/CWaypointGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedAnimationData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedJumpData.hpp"

namespace {
// Null when there is none.
inline const CEntityGOC* FindEntity(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}
} // namespace

inline bool CWaypointTargeting::IsPathOver(const CStateManager& mgr) const {
  if (mTargetId == kInvalidUniqueId) {
    return mDirection == kD_Over;
  }
  const CEntityGOC* const entity = FindEntity(mgr, mTargetId);
  return entity != nullptr && !entity->IsReallyActive();
}

inline CVector3f CWaypointTargeting::FindWaypointPosition(const CStateManager& mgr, TUniqueId id) const {
  const CEntityGOC* const entity = FindEntity(mgr, id);
  return entity != nullptr ? entity->Placement().mTranslation : CVector3f::skZeroVector;
}

CWaypointTargeting::CWaypointTargeting(float arrivalDistance, EEndOfPathBehavior endOfPath,
                                       ENotifyWaypointOnArrival notify)
: mTargetPoint(CVector3f::skZeroVector)
, mTargetId(kInvalidUniqueId)
, mPreviousTargetId(kInvalidUniqueId)
, mInitialTargetId(kInvalidUniqueId)
, mOwnerId(kInvalidUniqueId)
, mArrivalDistanceSquared(arrivalDistance * arrivalDistance)
, mDirection(kD_Forward)
, mEndOfPathBehavior(endOfPath)
, mNotifyOnArrival(notify == kNW_Yes)
, mHasArrived(false)
, mIgnoreHeight(false) {}

void CWaypointTargeting::Configure(TUniqueId owner, TUniqueId initialTarget,
                                   EIgnoreHeightOffsetForArrival ignoreHeight) {
  mOwnerId = owner;
  mInitialTargetId = initialTarget;
  mTargetId = initialTarget;
  mPreviousTargetId = kInvalidUniqueId;
  mIgnoreHeight = ignoreHeight == kIH_Yes;
}

void CWaypointTargeting::Reset() {
  mTargetPoint = CVector3f::skZeroVector;
  mTargetId = mInitialTargetId;
  mPreviousTargetId = kInvalidUniqueId;
  mDirection = kD_Forward;
  mHasArrived = false;
}

void CWaypointTargeting::SetTargetToInitialTarget() {
  ChangeTarget(mInitialTargetId);
  mHasArrived = false;
}

void CWaypointTargeting::SetTarget(const TUniqueId& id) {
  mPreviousTargetId = mTargetId;
  mTargetId = id;
  mHasArrived = false;
}

void CWaypointTargeting::ClearTarget() {
  mTargetId = kInvalidUniqueId;
  mPreviousTargetId = kInvalidUniqueId;
  mHasArrived = false;
}

CVector3f CWaypointTargeting::GetWaypointPosition(const CStateManager& mgr, TUniqueId id) const {
  return FindWaypointPosition(mgr, id);
}

void CWaypointTargeting::UpdateTargetPoint(CStateManager& mgr) { mTargetPoint = FindWaypointPosition(mgr, mTargetId); }

void CWaypointTargeting::CheckForTargetArrival(CStateManager& mgr, const CTransform4f& xf) {
  if (mTargetId == kInvalidUniqueId) {
    return;
  }
  CVector3f offset = xf.GetColumn(3) - mTargetPoint;
  if (mIgnoreHeight) {
    const CVector3f up = xf.GetColumn(1);
    offset = offset - up * CVector3f::Dot(offset, up);
  }
  if (!(offset.MagSquared() < mArrivalDistanceSquared)) {
    return;
  }
  mHasArrived = true;
  const CScriptedJumpDataGOC* jump = nullptr;
  const CScriptedAnimationDataGOC* animation = nullptr;
  if (mNotifyOnArrival) {
    if (const CEntityGOC* entity = FindEntity(mgr, mTargetId)) {
      if (CWaypointGOC* waypoint = FindComponent< CWaypointGOC >(mgr, *entity, 0xd898656d)) {
        waypoint->NotifyArrived(mgr, mOwnerId);
        jump = FindComponent< CScriptedJumpDataGOC >(mgr, *entity, 0x331613d1);
        animation = FindComponent< CScriptedAnimationDataGOC >(mgr, *entity, 0x80b94fcd);
      }
    }
  }
  SelectNextTarget(mgr);
  if (!IsPathOver(mgr)) {
    mTargetPoint = FindWaypointPosition(mgr, mTargetId);
    if (jump != nullptr) {
      const CGameObjectComponent* const owner = mgr.ObjectManager().ComponentById(mOwnerId);
      const CEntityGOC* const entity = owner != nullptr ? owner->EntityGOC() : nullptr;
      if (entity != nullptr) {
        if (CCreatureScriptedJumpBehaviorGOC* behavior =
                FindComponent< CCreatureScriptedJumpBehaviorGOC >(mgr, *entity, 0x51422a18)) {
          behavior->Jump(mTargetPoint, &jump->GetProperties());
        }
      }
      return;
    }
  }
  if (animation != nullptr && jump == nullptr) {
    const CGameObjectComponent* const owner = mgr.ObjectManager().ComponentById(mOwnerId);
    const CEntityGOC* const entity = owner != nullptr ? owner->EntityGOC() : nullptr;
    if (entity != nullptr) {
      if (CCreatureScriptedAnimationBehaviorGOC* behavior =
              FindComponent< CCreatureScriptedAnimationBehaviorGOC >(mgr, *entity, 0xabe969d)) {
        behavior->SetOneShotAnimation(NCreaturePasDefs::EScriptedOneShotAnimation(animation->GetProperties().x8_ + 1));
      }
    }
  }
}

void CWaypointTargeting::SelectNextTarget(CStateManager& mgr) {
  const CEntityGOC* const entity = FindEntity(mgr, mTargetId);
  if (entity == nullptr) {
    return;
  }
  const CWaypointGOC* const waypoint = FindComponent< CWaypointGOC >(mgr, *entity, 0xd898656d);
  if (waypoint == nullptr) {
    return;
  }
  TUniqueId next = mDirection == kD_Forward ? waypoint->GetNextActiveWaypointRandom(mgr, kInvalidUniqueId)
                                            : waypoint->GetPreviousActiveWaypointRandom(mgr);
  if (next == kInvalidUniqueId) {
    switch (mEndOfPathBehavior) {
    case kEP_Restart:
      next = mInitialTargetId;
      break;
    case kEP_Reverse:
      mDirection = mDirection == kD_Forward ? kD_Backward : kD_Forward;
      next = mDirection == kD_Forward ? waypoint->GetNextActiveWaypointRandom(mgr, next)
                                      : waypoint->GetPreviousActiveWaypointRandom(mgr);
      break;
    default:
      break;
    }
  }
  if (next != kInvalidUniqueId) {
    ChangeTarget(next);
  } else {
    mTargetId = kInvalidUniqueId;
    mPreviousTargetId = kInvalidUniqueId;
    mDirection = kD_Over;
  }
}

bool CWaypointTargeting::PathOver(const CStateManager& mgr) const { return IsPathOver(mgr); }

bool CWaypointTargeting::ReverseDirection(CStateManager& mgr) {
  const CEntityGOC* const entity = FindEntity(mgr, mTargetId);
  if (entity == nullptr) {
    return false;
  }
  const CWaypointGOC* const waypoint = FindComponent< CWaypointGOC >(mgr, *entity, 0xd898656d);
  if (waypoint == nullptr) {
    return false;
  }
  const TUniqueId next = mDirection != kD_Forward ? waypoint->GetNextActiveWaypointRandom(mgr, kInvalidUniqueId)
                                                  : waypoint->GetPreviousActiveWaypointRandom(mgr);
  if (next == kInvalidUniqueId) {
    return false;
  }
  ChangeTarget(next);
  mHasArrived = false;
  mDirection = mDirection == kD_Forward ? kD_Backward : kD_Forward;
  return true;
}
