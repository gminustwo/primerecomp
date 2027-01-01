#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionTargetedSpline.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CProjectileMotionTargetedSpline::CProjectileMotionTargetedSpline(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties)
, mStart(CVector3f::skZeroVector)
, mTarget(CVector3f::skZeroVector)
, mTime(0.f)
, mRate(GetData().mDuration > 1.1920929e-07f ? FastReciprocalF(GetData().mDuration) : 1.f) {}

CProjectileMotionTargetedSpline::~CProjectileMotionTargetedSpline() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionTargetedSpline, 0x2bfbe0b6)
TYPEDEF_CLASS_BUILDS(ProjectileMotionTargetedSpline, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionTargetedSpline::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionTargetedSpline::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  const CEntityGOC& entity = *projectile.EntityGOC();
  mStart = entity.Placement().mTranslation;
  const CStateManagerObject& objects = mgr.ObjectManager();
  switch (GetData().mProjectileSplineTargetType) { // names of the values aren't known
  case 0: {                                        // the linked object, or somewhere between two
    rstl::vector< TUniqueId > found;
    projectile.FindLinkedObjects_if(objects, projectile.GetTargetLink(), NEntityUtils::CIsValidEntityPredicate(),
                                    found);
    const int count = found.size();
    if (count == 0) {
      break;
    }
    const CGameObjectComponent* component = objects.GetComponentById(found[0]);
    const CEntityGOC* first = component ? component->EntityGOC() : nullptr;
    if (count == 1) {
      mTarget = first->Placement().mTranslation;
    } else {
      const CEntityGOC* second = objects.GetComponentById(found[1])->EntityGOC();
      const CVector3f& from = first->Placement().mTranslation;
      const CVector3f offset = second->Placement().mTranslation - from;
      mTarget = from + offset * entity.GetArea()->Random().Float();
    }
    return;
  }
  case 1:
    if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
      mTarget = GetTargetAimPosition(mgr, *player);
      return;
    }
    break;
  case 2: { // any of the linked objects, active ones first
    rstl::vector< TUniqueId > found;
    if (GetData().mOnlyActiveTargets) {
      projectile.FindLinkedObjects_if(objects, projectile.GetTargetLink(), NEntityUtils::CIsActiveEntityPredicate(),
                                      found);
    }
    if (found.empty()) {
      projectile.FindLinkedObjects(objects, projectile.GetTargetLink(), found);
    }
    if (found.empty()) {
      break;
    }
    const TUniqueId id = found[entity.GetArea()->Random().RangeI(0, found.size() - 1)];
    if (const CEntityGOC* target = NGOCUtils::GetRepresentativeEntity(id, mgr)) {
      mTarget = GetTargetAimPosition(mgr, *target);
      return;
    }
    break;
  }
  }
  mgr.ObjectManager().DeleteEntityRequest(projectile);
}

void CProjectileMotionTargetedSpline::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  mTime += dt;
  const float part = mTime * mRate;
  if (!(part <= 1.f)) {
    return;
  }
  const float progress = CMath::Clamp(0.f, GetData().mProgressSpline.EvaluateAt(part, nullptr), 1.f);
  const float height = GetData().mHeightSpline.EvaluateAt(progress, nullptr);
  CVector3f position = mStart + (mTarget - mStart) * progress;
  position.SetY(height + position.GetY());
  projectile.PhysicsGOC()->MoveToWR_OverrideVelocity(mgr, position);
}

void CProjectileMotionTargetedSpline::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionTargetedSpline::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return false;
}

bool CProjectileMotionTargetedSpline::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                      CDynamicActorCollisionGOC& collision,
                                                      const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionTargetedSpline::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                               CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionTargetedSpline::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionTargetedSpline::IsReflectAllowed() const { return true; }

void CProjectileMotionTargetedSpline::RequestSecondaryMotion() {}

CVector3f CProjectileMotionTargetedSpline::GetTargetAimPosition(const CStateManager& mgr,
                                                                const CEntityGOC& target) const {
  if (GetData().mAimAtCenter) {
    if (NGOCUtils::IsPlayer(target.GetUniqueId(), mgr)) {
      const CPhysicsObject* object = NEntityUtils::GetPhysicsObject(mgr, target);
      const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(target, mgr);
      const CVector3f position =
          object->PredictMotionState(*mgr.PhysicsWorld(), GetData().mPredictionTime).GetTranslation();
      return position + (bounds.valid() ? bounds->GetCenterPoint() : CVector3f::skZeroVector);
    }
    const rstl::optional_object< CAABox > bounds = NEntityUtils::GetTouchBounds(target, mgr);
    if (bounds.valid()) {
      return bounds->GetCenterPoint();
    }
  }
  return NEntityUtils::CalculateAimTargetPosition(mgr, target, -1, GetData().mPredictionTime);
}
