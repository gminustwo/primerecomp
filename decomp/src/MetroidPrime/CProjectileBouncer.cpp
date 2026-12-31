#include "MetroidPrime/CProjectileBouncer.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/Components/CProjectileGOC.hpp"
#include "rstl/optional_object.hpp"

CProjectileBouncer::CProjectileBouncer(const SLdrProjectileBounceData& data)
: mData(SLdrProjectileBounceData::MakeCopy(data)), mBounces(0), mNormal(0.f, 1.f, 0.f) {}

CProjectileBouncer::~CProjectileBouncer() {}

void CProjectileBouncer::SetupPhysicsObject(CStateManager& mgr, IProjectileGOC& projectile) {
  CPhysicsObject* const object = projectile.PhysicsGOC()->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  if (mData.mReflectVelocity) {
    object->State().SetBaseCoefficientOfRestitution(0.f);
    object->State().SetBaseCoefficientOfKineticFriction(1.f);
  } else {
    object->State().SetBaseCoefficientOfRestitution(mData.mRestitution);
    object->State().SetBaseCoefficientOfKineticFriction(mData.mKineticFriction);
  }
}

inline bool CProjectileBouncer::IsBlocked(const CCollisionContact& contact) const {
  const ulong filters = contact.GetMaterial().GetFilters();
  return ((filters & 1) && !mData.x5d_) || (filters & 4);
}

bool CProjectileBouncer::CheckForBounce(CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) const {
  bool bounce = false;
  for (int i = 0; i < list.GetCount(); ++i) {
    const CCollisionInfo& info = list.GetInfo(i);
    if (info.GetImpactCount() <= 0) {
      continue;
    }
    const CCollisionContact& contact = info.GetImpact(list, 0).GetOtherContact(collision.GetUniqueId());
    if (IsBlocked(contact)) {
      return false;
    }
    if ((mData.mBounceOffCeilings && NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal())) ||
        (mData.mBounceOffFloors && NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal()))) {
      bounce = true;
    } else if (mData.mBounceOffWalls) {
      bounce |= NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal());
    }
  }
  return bounce && mBounces < mData.mMaxBounces;
}

void CProjectileBouncer::DoBounce(CStateManager& mgr, IProjectileGOC& projectile, CDynamicActorCollisionGOC& collision,
                                  const CCollisionInfoList& list) {
  ++mBounces;
  TUniqueId hit = kInvalidUniqueId;
  for (const CCollisionInfo& info : list.GetInfos()) {
    if (info.GetImpactCount() <= 0) {
      continue;
    }
    const CCollisionContact& contact = info.GetImpact(list, 0).GetOtherContact(collision.GetUniqueId());
    if (IsBlocked(contact)) {
      continue;
    }
    if ((mData.mBounceOffCeilings && NCollisionUtils::is_ceiling(contact.GetMaterial(), contact.GetNormal())) ||
        (mData.mBounceOffFloors && NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) ||
        (mData.mBounceOffWalls && NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal()))) {
      mNormal = contact.GetNormal();
      hit = contact.GetScriptObjectId();
      break;
    }
  }

  CPhysicsState& state = projectile.PhysicsGOC()->PhysicsObject(mgr)->State();
  state.SetConstantForce(state.GetMass() * mData.mGravity * CVector3f::skDownVector);
  if (mData.mClearMover) {
    projectile.ClearMover();
  }
  if (mData.mReflectVelocity) {
    const CVector3f from = state.GetPreviousTranslation();
    const CVector3f to = state.GetTranslation();
    const CVector3f& old = state.GetPreviousVelocity();
    const CVector3f velocity = old - mNormal * (2.f * CVector3f::Dot(mNormal, old));
    state.SetVelocity(velocity);
    const CPhysicsWorld* const world = mgr.PhysicsWorld();
    // What is left of this frame's way.
    const float left = world->GetScaledTimeStep() * old.Magnitude() - (to - from).Magnitude();
    if (left > 0.f) {
      const CVector3f way = left * velocity.AsNormalizedOrZero();
      state.SetMomentumlessImpulse(1.f / world->GetScaledTimeStep() * (state.GetMass() * way));
    }
  } else if (mData.mSetVelocity) {
    const CVector3f& old = state.GetPreviousVelocity();
    const CVector3f direction = old - 2.f * (mNormal * CVector3f::Dot(old, mNormal));
    const CVector3f velocity(direction.GetX() >= 0.f ? mData.mVelocity.GetX() : -mData.mVelocity.GetX(),
                             direction.GetY() >= 0.f ? mData.mVelocity.GetY() : -mData.mVelocity.GetY(),
                             direction.GetZ() >= 0.f ? mData.mVelocity.GetZ() : -mData.mVelocity.GetZ());
    state.SetVelocity(velocity + projectile.GetOriginatorVelocity(
                                     NProjectile::EOriginatorVelocityOptions(mData.mOriginatorVelocityOptions), velocity));
  }

  projectile.QueueScriptMsgs(CProjectileGOC::skSE_BounceOriginatorIsOther, mgr, NScriptMsg::SOriginator(hit));
  const CEntityGOC* const entity = projectile.EntityGOC();
  CExplosionGOC::CreateExplosion(mgr, projectile.GetUniqueId(), entity->GetAreaId(), entity->Placement().mTransform,
                                 CVector3f::skOneVector, mData.mExplosionData,
                                 rstl::optional_object< CModelLightingData >(), kInvalidUniqueId);
}

void CProjectileBouncer::ResetForGeneration() {
  mBounces = 0;
  mNormal = CUnitVector3f(0.f, 1.f, 0.f);
}
