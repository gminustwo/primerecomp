#include "MetroidPrime/Cameras/Behaviors/CCollisionCameraBehavior.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CPassAllCollisionFilter.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/Behaviors/CLineOfSightCollisionCameraBehavior.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/Cameras/NCameraState.hpp"
#include "MetroidPrime/Cameras/NCameraTarget.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviorData.hpp"

CCollisionCameraBehavior::CCollisionCameraBehavior(const SLdrCollisionBehaviorData& data)
: CCameraBehavior(NCameraData::kCBT_Collision)
, mData(data)
, mFilter(CIncludeCollisionFilter(CCollisionFilterList(0x4000)),
          CExcludeCollisionFilter(CCollisionFilterList(1)))
, mSphere(kInvalidUniqueId, CCollisionMaterial::DefaultCollisionMaterial(),
          CSphere(CVector3f::skZeroVector, data.mRadius * 1.1f),
          CCollidableSphere::kTB_Unknown0) {}

CCollisionCameraBehavior::~CCollisionCameraBehavior() {}

void CCollisionCameraBehavior::Initialize(CStateManager& mgr, const CGameCamera& camera) {
  mSphere.SetScriptObjectId(camera.GetUniqueId());
}

void CCollisionCameraBehavior::Reset(CStateManager& mgr, const CGameCamera& camera,
                                     SCameraState& state) {
  CVector3f position;
  if (CLineOfSightCollisionCameraBehavior::TryGetLineOfSightPosition(
          mgr, camera, state, mData.mRadius, mFilter,
          NCameraTarget::ELookAtType(mData.mLookAtType), mData.mOffset, position)) {
    NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
  }
}

void CCollisionCameraBehavior::ResetFrom(CStateManager& mgr, const CGameCamera& from,
                                         const CGameCamera& camera, SCameraState& state) {
  Reset(mgr, camera, state);
}

// From where it was last toward where it wants to be: stops at what is in the way, then slides
// along it.
void CCollisionCameraBehavior::Update(CStateManager& mgr, float dt, const CGameCamera& camera,
                                      SCameraState& state) {
  const CVector3f forward = state.mTransform.GetColumn(2);
  const CVector3f goal = state.mTransform.GetColumn(3);
  CVector3f position = camera.GetPlacement().mTranslation;
  CTransform4f xf = state.mTransform;
  CCollisionInfoList collisions;
  // Out of what it is in by now.
  int tries = 5;
  for (; tries > 0; --tries) {
    xf.SetTranslation(position);
    collisions.Clear();
    if (!NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), mSphere, xf, mFilter,
                                                  CPassAllCollisionFilter(), collisions)) {
      break;
    }
    CVector3f normal = CVector3f::skUpVector;
    float depth = 3.4028235e38f;
    for (CCollisionInfoList::infos::const_iterator it = collisions.GetInfos().begin();
         it != collisions.GetInfos().end(); ++it) {
      const int count = it->GetImpactCount();
      for (int i = 0; i < count; ++i) {
        const CCollisionContact& contact =
            it->GetImpact(collisions, i).GetOtherContact(camera.GetUniqueId());
        if (contact.GetDepth() <= 0.f) {
          tries = 0;
          break;
        }
        if (contact.GetDepth() < depth) {
          normal = contact.GetNormal();
          depth = contact.GetDepth();
        }
      }
    }
    position = position + normal * depth;
  }
  if (tries <= 0) {
    return;
  }

  CVector3f motion = goal - position;
  if (!motion.IsNormalizable()) {
    return;
  }
  CVector3f direction = motion;
  float distance = direction.NormalizeWithMagnitude();
  // The game never registers its destructor.
  [[clang::no_destroy]] static const CExcludeCollisionFilter kMaterialFilter(CCollisionFilterList(4));
  if (!NPhysicsCollision::GetSweptCollision_Boolean(
          *mgr.PhysicsWorld(), CSphere(position, mData.mRadius), mFilter, kMaterialFilter,
          CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()), distance)) {
    return;
  }
  bool hasMoved = false;
  {
    CCollisionInfoList surfaces;
    if (NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), mSphere, xf, mFilter,
                                                 CPassAllCollisionFilter(), surfaces)) {
      const float forwardMotion = CVector3f::Dot(forward, motion);
      CVector3f normal = CVector3f::skUpVector;
      float depth = 3.4028235e38f;
      for (CCollisionInfoList::infos::const_iterator it = surfaces.GetInfos().begin();
           it != surfaces.GetInfos().end(); ++it) {
        const int count = it->GetImpactCount();
        for (int i = 0; i < count; ++i) {
          const CCollisionContact& contact =
              it->GetImpact(surfaces, i).GetOtherContact(camera.GetUniqueId());
          if (contact.GetDepth() < depth) {
            normal = contact.GetNormal();
            depth = contact.GetDepth();
          }
        }
      }
      position = normal * depth + (direction * distance + position);
      motion = goal - position;
      motion = motion - normal * CVector3f::Dot(normal, motion);
      if (motion.IsNormalizable()) {
        direction = motion;
        distance = direction.NormalizeWithMagnitude();
        if (NPhysicsCollision::GetSweptCollision_Boolean(
                *mgr.PhysicsWorld(), CSphere(position, mData.mRadius), mFilter, kMaterialFilter,
                CUnitVector3f(direction.GetX(), direction.GetY(), direction.GetZ()), distance)) {
          distance = CMath::FastMax(0.f, distance + mData.mRadius * -0.1f);
        }
        position = direction * distance + position;
        hasMoved = true;
      }
      // Not if that brings it no nearer to the target.
      if (forwardMotion > 0.f && CVector3f::Dot(forward, goal - position) + 1e-5f >= forwardMotion) {
        hasMoved = false;
      }
    }
  }
  if (hasMoved) {
    NCameraState::set_translation_adjust_for_look_at(position, state, CVector3f::skUpVector);
  }
}
