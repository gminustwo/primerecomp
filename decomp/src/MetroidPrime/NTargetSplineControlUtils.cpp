#include "MetroidPrime/NTargetSplineControlUtils.hpp"

#include "Kyoto/Math/CConvergence.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NPlayerOrbitTarget.hpp"
#include "MetroidPrime/NProjectile.hpp"

TUniqueId NTargetSplineControlUtils::FindTarget(const CStateManager& mgr, const ISplineMotionContext& context,
                                                ESplineTargetType type,
                                                NSplineMotionGOC::EAllowInactiveTargets allowInactive) {
  TUniqueId id = kInvalidUniqueId; // a component's
  switch (int(type)) {
  case 0:
    return context.GetTargetObjectId(mgr, NSplineMotionGOC::kTP_Unknown0, allowInactive);
  case 1:
    return context.GetTargetObjectId(mgr, NSplineMotionGOC::kTP_Unknown1, allowInactive);
  case 2: {
    const CEntityGOC* const player = mgr.GameData()->GetPlayer();
    return player != nullptr ? player->GetUniqueId() : kInvalidUniqueId;
  }
  case 3:
    return mgr.DisplayManager()->GetCameraManager()->GetCurrentCameraId();
  case 4:
  case 5:
    id = NProjectile::find_closest_creature(mgr, context.GetEntityGOC()->Placement().mTranslation);
    break;
  case 6:
    id = NPlayerOrbitTarget::FindClosestOrbitTarget(mgr, context.GetEntityGOC()->Placement().mTranslation);
    break;
  default:
    return kInvalidUniqueId;
  }
  if (const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id)) {
    return component->EntityGOC()->GetUniqueId();
  }
  return kInvalidUniqueId;
}

TUniqueId NTargetSplineControlUtils::FilterTargetsByThreshold(const CStateManager& mgr,
                                                              const ISplineMotionContext& context, TUniqueId target,
                                                              TUniqueId oldTarget, float threshold) {
  const CEntityGOC::SPlacement& placement = context.GetEntityGOC()->Placement();
  const CEntityGOC* entity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(target));
  if (entity == nullptr || oldTarget == kInvalidUniqueId || oldTarget == target || !(threshold > 0.f)) {
    return target;
  }
  const CEntityGOC* oldEntity = CEntityGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(oldTarget));
  float oldDistance = 3.4028235e38f;
  if (oldEntity != nullptr) {
    oldDistance = (oldEntity->Placement().mTranslation - placement.mTranslation).MagSquared();
  }
  const float distance = (entity->Placement().mTranslation - placement.mTranslation).MagSquared();
  return distance >= __builtin_elementwise_maximum(oldDistance - threshold * threshold, 0.f) ? oldTarget : target;
}

void NTargetSplineControlUtils::ApplyConvergence(const ISplineMotionContext& context, CVector3f target,
                                                 CVector3f& position, rstl::single_ptr< CConvergence >& convergence) {
  const float dt = context.GetDeltaTime();
  if (!(dt > 0.f) || convergence.get() == nullptr) {
    position = target;
    if (convergence.get() != nullptr) {
      convergence->ResetToValue(0.f);
    }
    return;
  }
  // What converges is the distance, always to 0.
  CVector3f toTarget = target - position;
  const float distance = toTarget.IsNormalizable() ? toTarget.NormalizeWithMagnitude() : 0.f;
  convergence->SetValue(distance);
  position = target - toTarget * convergence->Update(dt);
}

void NTargetSplineControlUtils::AcquireHeading(const CEntityGOC* target, CTransform4f from, CVector3f position,
                                               CVector3f offset, EOffsetInLocalSpace offsetInLocalSpace,
                                               CVector3f& heading) {
  if ((position - from.GetColumn(3)).IsNormalizable()) {
    if (offsetInLocalSpace == kOLS_Yes) {
      offset = target->Placement().mTransform.GetRotation() * offset;
    }
    heading = position + offset - from.GetColumn(3);
  }
}

// From what it moved in the last step.
CVector3f NTargetSplineControlUtils::PredictTargetPosition(const CStateManager& mgr, const CEntityGOC* target,
                                                           EPredictPositionFlags flags, float time) {
  CVector3f position = target->Placement().mTranslation;
  if (flags == kPPF_Full || flags == kPPF_KeepHeight) {
    if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, *target)) {
      const CPhysicsState& state = object->GetState();
      const CVector3f moved = state.GetTranslation() - state.GetPreviousTranslation();
      CVector3f velocity = moved * (1.f / mgr.PhysicsWorld()->GetScaledTimeStep());
      if (flags == kPPF_KeepHeight) {
        velocity.SetY(0.f);
      }
      position += velocity * time;
    }
  }
  return position;
}
