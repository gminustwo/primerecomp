#pragma once

#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/Cameras/CCameraBehavior.hpp"
#include "MetroidPrime/Cameras/CCameraColliderGroup.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

class CPhysicsWorld;
class CTransform4f;
struct SLdrColliderPositionBehaviorData;

// Moves the camera sideways, to where rings of colliders around it aren't in walls and still see
// the target.
class CColliderPositionBehavior : public CCameraBehavior {
public:
  CColliderPositionBehavior(const SLdrColliderPositionBehaviorData& data);
  ~CColliderPositionBehavior() override;
  void Initialize(CStateManager& mgr, const CGameCamera& camera) override;
  void Reset(CStateManager& mgr, const CGameCamera& camera, SCameraState& state) override;
  void ResetFrom(CStateManager& mgr, const CGameCamera& from, const CGameCamera& camera,
                 SCameraState& state) override;
  void Update(CStateManager& mgr, float dt, const CGameCamera& camera, SCameraState& state) override;

private:
  void ForceCollidersPosition(const CVector3f& position);
  CVector3f ApplyColliders(const CGameCamera& camera, bool& obscured);
  void AvoidGeometryFull(const CTransform4f& xf, const NPhysicsTypes::CPhysicsNearList& nearList,
                         const CPhysicsWorld& world, const CVector3f& lookPosition);
  void AvoidGeometry(const CTransform4f& xf, const NPhysicsTypes::CPhysicsNearList& nearList,
                     const CPhysicsWorld& world, const CVector3f& lookPosition);
  void UpdateColliderDistances();
  CVector3f MoveCollisionActor(const CVector3f& position, float dt, CStateManager& mgr);
  CVector3f TweenVelocity(const CVector3f& from, const CVector3f& to, float speed, float dt);

  const SLdrColliderPositionBehaviorData& mData;
  rstl::vector< CCameraColliderGroup > mColliderGroups;
  int mNextGroup;
  float mDistanceFactor; // goes to 1 with time
  CAABox mBounds;
  CVector3f mWantedOffset; // in the camera's space
  CVector3f mOffset;
  bool mResetPending;
  bool mUpdateAllGroups;
  CIncludeExcludeCollisionFilter mFilter;
  rstl::single_ptr< CConvergence > mConvergence;
  TPhysicsObjectId mPhysicsObjectId;
  int x9c_;
};
CHECK_SIZEOF(CColliderPositionBehavior, 0xa0);
