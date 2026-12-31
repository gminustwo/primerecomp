#include "MetroidPrime/Cameras/Behaviors/CColliderPositionBehavior.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColliderGroup.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColliderPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/ConvergenceData/LdrToConvergence.hpp"

static const float kStartAngle = -1.5707964f;
static const float kFullCircle = 6.2831855f;

CColliderPositionBehavior::CColliderPositionBehavior(const SLdrColliderPositionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_ColliderPosition)
, mData(data)
, mNextGroup(0)
, mDistanceFactor(data.mInitialDistanceFactor)
, mBounds(CAABox::skZeroBox)
, mWantedOffset(CVector3f::skZeroVector)
, mOffset(CVector3f::skZeroVector)
, mResetPending(false)
, mUpdateAllGroups(false)
, mFilter(CIncludeCollisionFilter(CCollisionFilterList(0x4000)),
          CExcludeCollisionFilter(CCollisionFilterList(1)))
, mConvergence(LdrToConvergence(data.mConvergence))
, mPhysicsObjectId(kInvalidPhysicsObjectId)
, x9c_(0) {
  mColliderGroups.reserve(mData.mColliderGroups.size());
  for (int i = 0; i < mData.mColliderGroups.size(); ++i) {
    const SLdrColliderGroup& group = mData.mColliderGroups[i];
    mColliderGroups.push_back(CCameraColliderGroup());
    mColliderGroups.back().SetupColliders(group.mDistance, group.mLowerHeightFactor,
                                          group.mUpperHeightFactor, group.mColliderCount,
                                          kStartAngle, kFullCircle);
  }
}

CColliderPositionBehavior::~CColliderPositionBehavior() {}

void CColliderPositionBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {}

void CColliderPositionBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                      SCameraState& state) {
  mConvergence->ResetToValue(0.f);
  mResetPending = true;
}

void CColliderPositionBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                          const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

void CColliderPositionBehavior::ForceCollidersPosition(const CVector3f& position) {
  mOffset = CVector3f::skZeroVector;
  mWantedOffset = CVector3f::skZeroVector;
  for (CCameraColliderGroup& group : mColliderGroups) {
    group.TeleportColliders(position);
  }
}

// How far the middle of the free colliders is from the middle of all.
CVector3f CColliderPositionBehavior::ApplyColliders(const CGameCamera& camera, bool& obscured) {
  obscured = false;
  float x = 0.f;
  float y = 0.f;
  for (int i = 0; i < mColliderGroups.size(); ++i) {
    const CCameraColliderGroup& group = mColliderGroups[i];
    const SLdrColliderGroup& data = mData.mColliderGroups[i];
    x += group.GetCentroid().GetX() - group.GetDesiredCentroid().GetX();
    y += group.GetCentroid().GetY() - group.GetDesiredCentroid().GetY();
    if (group.CountObscuredColliders() >= data.mObscuredCount) {
      x *= mData.mObscuredHorizontalFactor;
      y *= mData.mObscuredVerticalFactor;
      obscured = true;
    }
  }

  const float scale = FastReciprocalF(float(mColliderGroups.size()));
  const float larger = CMath::FastMax(__builtin_fabsf(x), __builtin_fabsf(y));
  x = CMath::FastFSel(x, larger, -larger) * scale;
  y = y * scale;
  if (__builtin_fabsf(x) < 0.05f) {
    x = 0.f;
  }
  if (__builtin_fabsf(y) < 0.05f) {
    y = 0.f;
  }
  return CVector3f(CMath::Clamp(-mData.mMaxHorizontalOffset, x, mData.mMaxHorizontalOffset),
                   CMath::Clamp(-mData.mMaxVerticalOffset, y, mData.mMaxVerticalOffset), 0.f);
}

void CColliderPositionBehavior::AvoidGeometryFull(const CTransform4f& xf,
                                                  const NPhysicsTypes::CPhysicsNearList& nearList,
                                                  const CPhysicsWorld& world,
                                                  const CVector3f& lookPosition) {
  for (int i = 0; i < mColliderGroups.size(); ++i) {
    mColliderGroups[i].Update(xf, lookPosition, mData.mColliderGroups[i].mCastsPerFrame,
                              mData.mLookAtRingScale, nearList, world, mFilter);
  }
  mNextGroup = 0;
}

// Only one of the groups in each frame.
void CColliderPositionBehavior::AvoidGeometry(const CTransform4f& xf,
                                              const NPhysicsTypes::CPhysicsNearList& nearList,
                                              const CPhysicsWorld& world,
                                              const CVector3f& lookPosition) {
  mColliderGroups[mNextGroup].Update(xf, lookPosition,
                                     mData.mColliderGroups[mNextGroup].mCastsPerFrame,
                                     mData.mLookAtRingScale, nearList, world, mFilter);
  ++mNextGroup;
  if (mNextGroup >= mColliderGroups.size()) {
    mNextGroup = 0;
  }
}

void CColliderPositionBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                       SCameraState& state) {
  if (CGameCamera::GetWatchedObjectById(mgr, state.mWatchedObject) == nullptr) {
    return;
  }
  if (mResetPending) {
    const CVector3f position = NCameraState::get_desired_position(state);
    ForceCollidersPosition(position);
    UpdateColliderDistances();
    mResetPending = false;
  }

  mBounds = mColliderGroups.back().CalculateCollidersBoundingBox();
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), mBounds, mPhysicsObjectId, nearList);
  if (!(__builtin_fabsf(1.f - mDistanceFactor) < 0.00001f)) {
    mDistanceFactor += (1.f - mDistanceFactor) * dt * 2.f;
    UpdateColliderDistances();
  }

  const CVector3f position = state.mTransform.GetTranslation();
  const CVector3f lookAt = NCameraTarget::get_target_look_at(
      mgr, camera, state.mWatchedObject, NCameraTarget::ELookAtType(mData.mLookAtType));
  const CVector3f goal = lookAt + state.mTransform.Rotate(mData.mLookAtOffset);
  CVector3f toGoal = goal - position;
  const float goalDistance = toGoal.IsNormalizable() ? toGoal.NormalizeWithMagnitude() : 0.f;
  const CVector3f toLookAt = lookAt - position;
  const float depth = toLookAt.IsNormalizable()
                          ? CVector3f::Dot(state.mTransform.GetColumn(2), toLookAt)
                          : goalDistance;
  const CVector3f lookPosition = position + toGoal * depth;
  if (mUpdateAllGroups) {
    AvoidGeometryFull(state.mTransform, nearList, *mgr.PhysicsWorld(), lookPosition);
  } else {
    AvoidGeometry(state.mTransform, nearList, *mgr.PhysicsWorld(), lookPosition);
  }

  bool obscured = false;
  mWantedOffset = ApplyColliders(camera, obscured);
  CVector3f way = mOffset - mWantedOffset;
  mConvergence->SetValue(way.IsNormalizable() ? way.NormalizeWithMagnitude() : 0.f);
  float timeScale = 1.f;
  if (mWantedOffset.GetX() == 0.f && mWantedOffset.GetY() == 0.f && mWantedOffset.GetZ() == 0.f) {
    timeScale = mData.mReturnTimeScale;
  } else if (obscured) {
    timeScale = mData.mObscuredTimeScale;
  }
  mOffset = way * mConvergence->Update(timeScale * dt) + mWantedOffset;

  // As far from the target as before.
  const CVector3f fromGoal = position + state.mTransform.Rotate(mOffset) - goal;
  CVector3f moved = goal + fromGoal.AsNormalizedOrZero() * goalDistance;
  if (x9c_ > 0) {
    moved = MoveCollisionActor(moved, dt, mgr);
  }
  NCameraState::set_translation_adjust_for_look_at(moved, state, CVector3f::skUpVector);
}

void CColliderPositionBehavior::UpdateColliderDistances() {
  for (int i = 0; i < mColliderGroups.size(); ++i) {
    mColliderGroups[i].UpdateDistances(mData.mColliderGroups[i].mDistance * mDistanceFactor, 1.f,
                                       kStartAngle, kFullCircle);
  }
}

CVector3f CColliderPositionBehavior::MoveCollisionActor(const CVector3f& position, float dt,
                                                        CStateManager& mgr) {
  return position;
}

CVector3f CColliderPositionBehavior::TweenVelocity(const CVector3f& from, const CVector3f& to,
                                                   float speed, float dt) {
  CVector3f way = to - from;
  if (way.IsNormalizable()) {
    const float distance = way.NormalizeWithMagnitude();
    return from + way * speed * dt * CMath::Clamp(-1.f, distance / (speed * dt), 1.f);
  }
  return to;
}
