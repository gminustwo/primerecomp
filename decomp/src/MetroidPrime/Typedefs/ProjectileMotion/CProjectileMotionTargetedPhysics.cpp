#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionTargetedPhysics.hpp"

#include "Collision/CCollidableAABoxTree.hpp"
#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"
#include "MetroidPrime/Components/CScoringGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NEntityPredicates.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NProjectile.hpp"

extern "C" double atan(double);

static const EGOComponentType skCT_Scoring = EGOComponentType(0x7d3512d7);
static const EComponentInterfaceType skObjectSelectorInterface = EComponentInterfaceType(0xed02de02);
static const ETypedefInterfaceType skTargetedPhysics = ETypedefInterfaceType(0x346ed8ef);

CProjectileMotionTargetedPhysics::CProjectileMotionTargetedPhysics(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties)
, mAimTargeting(IAimTargeting::BuildFromScriptData(
      reinterpret_cast< const rstl::rc_ptr< SLdrIAimTargeting >& >(GetData().mAimTargeting)))
, mStart(CVector3f::skZeroVector)
, mVelocity(CVector3f::skZeroVector)
, mTarget(CVector3f::skZeroVector)
, mGravity(0.f)
, mTime(0.f) {}

CProjectileMotionTargetedPhysics::~CProjectileMotionTargetedPhysics() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionTargetedPhysics, 0x346ed8ef)
TYPEDEF_CLASS_BUILDS(ProjectileMotionTargetedPhysics, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionTargetedPhysics::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

// One of the objects that the projectile is linked to, at random; of a selector the object it has selected.
static inline const CEntityGOC* FindLinkedTarget(IProjectileGOC& projectile, CStateManager& mgr, bool onlyActive) {
  rstl::vector< TUniqueId > linked;
  if (onlyActive) {
    projectile.FindLinkedObjects_if(mgr.ObjectManager(), projectile.GetTargetLink(),
                                    NEntityUtils::CIsActiveEntityPredicate(),
                                    linked);
  }
  if (linked.empty()) {
    projectile.FindLinkedObjects(mgr.ObjectManager(), projectile.GetTargetLink(), linked);
    if (linked.empty()) {
      return nullptr;
    }
  }
  const int which = projectile.EntityGOC()->GetArea()->Random().RangeI(0, linked.size() - 1);
  const CEntityGOC* const entity = NGOCUtils::GetRepresentativeEntity(linked[which], mgr);
  if (entity == nullptr) {
    return nullptr;
  }
  const TUniqueId id = entity->GetFirstComponentByInterfaceType(mgr.ObjectManager(), skObjectSelectorInterface);
  if (const CObjectSelectorGOC* const selector =
          CObjectSelectorGOC::CastToConstPtr(mgr.ObjectManager().GetComponentById(id))) {
    if (const CEntityGOC* const selected = NGOCUtils::GetRepresentativeEntity(selector->GetSelectedId(), mgr)) {
      return selected;
    }
  }
  return entity;
}

static inline const CEntityGOC* GetEntityOf(CStateManager& mgr, const TUniqueId& id) {
  const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(id);
  return component != nullptr ? component->EntityGOC() : nullptr;
}

// The one with the lowest score.
static inline const CEntityGOC* FindScoredTarget(IProjectileGOC& projectile, CStateManager& mgr,
                                                 const CDataEnumBitField& types) {
  const TUniqueId id = projectile.EntityGOC()->GetFirstComponentByComponentType(skCT_Scoring);
  if (id == kInvalidUniqueId) {
    return nullptr;
  }
  const CScoringGOC* const scoring = static_cast< const CScoringGOC* >(mgr.ObjectManager().ComponentById(id));
  if (scoring == nullptr) {
    return nullptr;
  }
  CScoringGOC::TScores valid;
  CScoringGOC::TScores others;
  CScoringGOC::TScores all;
  scoring->Score(mgr, types, valid, others, all);
  if (valid.empty()) {
    return nullptr;
  }
  float lowest = 3.4028235e+38f;
  TUniqueId best = kInvalidUniqueId;
  for (const CScoringGOC::CScoringData& score : valid) {
    if (score.mScore < lowest) {
      best = score.mEntityId;
      lowest = score.mScore;
    }
  }
  return GetEntityOf(mgr, best);
}

void CProjectileMotionTargetedPhysics::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  CEntityGOC& self = *projectile.EntityGOC();
  mTarget = CVector3f::skZeroVector;
  CVector3f targetVelocity = CVector3f::skZeroVector;
  CVector3f targetAcceleration = CVector3f::skZeroVector;
  const CEntityGOC* target = nullptr;
  bool isOnGround = false;
  bool isPlace = false;

  switch (GetData().mProjectilePhysicsTargetType) {
  case 0:
    target = FindLinkedTarget(projectile, mgr, GetData().mOnlyActiveTargets);
    break;
  case 1:
    target = mgr.GameData()->GetPlayer();
    break;
  case 2:
    target = mgr.GameData()->GetPlayer();
    isOnGround = true;
    break;
  case 3: {
    rstl::vector< TUniqueId > linked;
    projectile.FindLinkedObjects_if(mgr.ObjectManager(), projectile.GetTargetLink(),
                                    NEntityUtils::CIsValidEntityPredicate(),
                                    linked);
    if (linked.empty()) {
      break;
    }
    isPlace = true;
    const CEntityGOC* const first = NGOCUtils::GetRepresentativeEntity(linked[0], mgr);
    if (linked.size() == 1) {
      mTarget = first->Placement().mTranslation;
    } else {
      const CEntityGOC* const second = NGOCUtils::GetRepresentativeEntity(linked[1], mgr);
      const CVector3f across = second->Placement().mTranslation - first->Placement().mTranslation;
      const float part = self.GetArea()->Random().Float();
      mTarget = across * part + first->Placement().mTranslation;
    }
    break;
  }
  case 4:
    target = GetEntityOf(
        mgr, NProjectile::find_closest_creature(mgr, projectile.EntityGOC()->Placement().mTranslation));
    break;
  case 5: {
    const TUniqueId originator = projectile.GetOriginatorEntityId();
    target = GetEntityOf(
        mgr, NProjectile::find_closest_creature(mgr, projectile.EntityGOC()->Placement().mTranslation, originator));
    break;
  }
  case 6:
    target = NGOCUtils::GetRepresentativeEntity(projectile.GetOriginatorEntityId(), mgr);
    break;
  case 7:
  case 8:
    if (const CEntityGOC* const originator =
            NGOCUtils::GetRepresentativeEntity(projectile.GetOriginatorEntityId(), mgr)) {
      target = GetEntityOf(mgr, NActorTargeting::GetMostRecentTargetOfEntity(mgr, *originator, 2.f));
    }
    break;
  case 9:
    target = FindScoredTarget(projectile, mgr, GetData().x10_);
    break;
  }
  if (target == nullptr && !isPlace) {
    mgr.ObjectManager().DeleteEntityRequest(projectile);
    return;
  }

  bool isAimed = false;
  if (target != nullptr) {
    if (mAimTargeting.get() != nullptr) {
      const CEntityGOC* const originator =
          NGOCUtils::GetRepresentativeEntity(projectile.GetOriginatorEntityId(), mgr);
      if (originator == nullptr) {
        mgr.ObjectManager().DeleteEntityRequest(projectile);
        return;
      }
      const IAimTargeting::SAimTargetData aim =
          mAimTargeting->CalculateAimTargetData(mgr, *originator, *target, -1, 0.f);
      mTarget = aim.mPosition;
      targetVelocity = aim.mVelocity;
      targetAcceleration = aim.mAcceleration;
      isAimed = true;
    } else {
      mTarget = NEntityUtils::CalculateAimTargetPosition(mgr, *target, -1, GetData().mPredictionTime);
      if (GetData().x112_) {
        const rstl::optional_object< CTransform4f > cover =
            NCover::GetFiringFromCoverTransformForEntity(mgr, *target);
        if (cover.valid()) {
          const CVector2f forward(cover->Get(0, 2), cover->Get(2, 2));
          const CVector2f here(self.Placement().mTranslation.GetX() - cover->Get(0, 3),
                               self.Placement().mTranslation.GetZ() - cover->Get(2, 3));
          if (CVector2f::IsAngleBetweenLessThan(forward, here, CRelAngle::FromDegrees(GetData().x104_))) {
            mTarget = cover->GetColumn(3);
          }
        }
      }
      if (isOnGround) {
        CVector3f ground = mTarget;
        static const CCollisionFilterList skFilters(0x8000);
        [[clang::no_destroy]] static const CIncludeCollisionFilter skGroundFilter(skFilters);
        NPhysicsCollision::SRayResult result;
        const CFixedLengthRay ray(mTarget + CVector3f(0.f, 1.1920929e-07f, 0.f), mTarget + CVector3f(0.f, -20.f, 0.f));
        if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, skGroundFilter, result) == 2) {
          ground.SetY(result.mDistance * ray.GetDirection().GetY() + ray.GetStart().GetY());
        }
        mTarget = ground;
      }
    }
  }

  mStart = self.Placement().mTranslation;
  if (GetData().mLimitHorizontalDistance) {
    const float side = projectile.GetOriginatorRotation().Get(0, 2) >= 0.f ? 1.f : -1.f;
    const float distance = side * (mTarget.GetX() - mStart.GetX());
    mTarget.SetX(mStart.GetX() + side * CMath::FastMin(CMath::FastMax(GetData().mMinHorizontalDistance, distance),
                                                       GetData().mMaxHorizontalDistance));
  }
  if (GetData().mLimitVerticalDistance) {
    const float distance = mTarget.GetY() - mStart.GetY();
    mTarget.SetY(mStart.GetY() + CMath::FastMin(CMath::FastMax(GetData().mMinVerticalDistance, distance),
                                                GetData().mMaxVerticalDistance));
  }
  if (GetData().mLimitDistance) {
    const float distance = (mTarget - mStart).Magnitude();
    if (distance > 0.f) {
      const CVector3f direction = (mTarget - mStart) * (1.f / distance);
      mTarget = mStart + direction * CMath::FastMin(CMath::FastMax(GetData().mMinDistance, distance),
                                                    GetData().mMaxDistance);
    }
  }
  if (GetData().x110_) {
    // Goes on past the target until a box of that size fits; after 5 tries it stays where it was.
    const CVector3f half = CVector3f(1.f, 1.f, 1.f) * GetData().x100_ * 0.5f;
    CAABox box(mTarget - half, half + mTarget);
    const CIncludeCollisionFilter filter(
        NCollisionFilterUtils::build_collision_filter_list(GetData().mCollisionFilters));
    float distance = (mTarget - mStart).Magnitude();
    if (distance > 0.f) {
      const CVector3f direction = (mTarget - mStart) * (1.f / distance);
      CCollisionInfoList list;
      for (int i = 0; i < 5; ++i) {
        if (!NPhysicsCollision::GetCollisionWithWorld(*mgr.PhysicsWorld(), box, filter, list)) {
          mTarget = direction * distance + mStart;
          break;
        }
        distance += (box.GetMaxPoint().GetX() - box.GetMinPoint().GetX()) * 0.5f;
        box = box.GetTranslatedAABox(mStart + direction * distance - box.GetCenterPoint());
      }
    }
  }
  if (GetData().x111_) {
    const CTransform4f xf = CTransform4f::LookAt(mStart, mTarget, CVector3f::skUpVector, 1.9073486e-06f);
    if (CPhysicsObject* const object = projectile.PhysicsGOC()->PhysicsObject(mgr)) {
      object->TeleportObject(xf, CPhysicsObject::kRP_No);
      projectile.EntityGOC()->SetTransform(xf);
    }
  }

  switch (GetData().mProjectilePhysicsTargetCalculatedValue) {
  case 0: { // the velocity to get there in that time
    const float time = GetData().xd8_;
    mGravity = GetData().xd0_;
    mVelocity = CVector3f((mTarget.GetX() - mStart.GetX()) / time,
                          (mTarget.GetY() + time * (time * (mGravity * 0.5f)) - mStart.GetY()) / time,
                          (mTarget.GetZ() - mStart.GetZ()) / time);
    TryApplyInaccuracy(mgr, projectile, target, mStart, mGravity, mVelocity, mTarget);
    break;
  }
  case 1: { // the velocity for an arc of that height
    const float up = mTarget.GetY() - mStart.GetY();
    const float height = up < GetData().xd4_ ? GetData().xd4_ : up;
    mGravity = GetData().xd0_;
    float time = CMath::SqrtF(height / (mGravity * 0.5f));
    const float speed = time * mGravity;
    if (!(height > GetData().xd4_)) {
      float roots[4] = {0.f, 0.f, 0.f, 0.f};
      const int count = CMath::SolveQuadratic(mGravity * -0.5f, speed, mStart.GetY() - mTarget.GetY(), roots);
      time = count == 2 ? (roots[1] < roots[0] ? roots[0] : roots[1]) : roots[0];
    }
    mVelocity = CVector3f((mTarget.GetX() - mStart.GetX()) / time, speed, (mTarget.GetZ() - mStart.GetZ()) / time);
    break;
  }
  case 2: { // the gravity for an arc of that height in that time
    const float time = GetData().xd8_;
    const float up = mTarget.GetY() - mStart.GetY();
    const float height = up < GetData().xd4_ ? GetData().xd4_ : up;
    float speed;
    if (height < 1.1920929e-07f) {
      speed = 0.f;
    } else if (height > GetData().xd4_) {
      speed = (height + height) / time;
    } else {
      float roots[4] = {0.f, 0.f, 0.f, 0.f};
      const int count = CMath::SolveQuadratic(time * (time * -0.25f), height * time,
                                              (mStart.GetY() - mTarget.GetY()) * height, roots);
      speed = count == 2 ? (roots[1] < roots[0] ? roots[0] : roots[1]) : roots[0];
    }
    mVelocity =
        CVector3f((mTarget.GetX() - mStart.GetX()) / time, speed, (mTarget.GetZ() - mStart.GetZ()) / time);
    if (height < 1.1920929e-07f) {
      mGravity = (mStart.GetY() - mTarget.GetY()) / (GetData().xd8_ * (GetData().xd8_ * 0.5f));
    } else {
      mGravity = speed * (speed * 0.5f) / height;
    }
    TryApplyInaccuracy(mgr, projectile, target, mStart, mGravity, mVelocity, mTarget);
    break;
  }
  case 3: { // straight at it
    mGravity = GetData().xd0_;
    const CVector3f direction = mTarget - mStart;
    if (!direction.IsNormalizable()) {
      mVelocity = CVector3f::skZeroVector;
      break;
    }
    mVelocity = GetData().xdc_ * direction.AsNormalized();
    TryApplyInaccuracy(mgr, projectile, target, mStart, GetData().xd0_, mVelocity, mTarget);
    break;
  }
  case 4: { // where a target that moves will be
    const NProjectile::CProjectileConstraints constraints(GetData().mProjectileConstraints);
    CVector3f velocity;
    CVector3f position;
    bool hits = false;
    if (isAimed) {
      hits = NProjectile::PredictArcProjectileIntersectionPosition(
          mTarget, targetVelocity, targetAcceleration, mStart,
          rstl::optional_object< CTransform4f >(self.Placement().mTransform), GetData().xd0_, constraints, velocity,
          position);
    } else if (target != nullptr) {
      hits = NProjectile::PredictArcProjectileIntersectionPosition(
          mgr, *target, mStart, rstl::optional_object< CTransform4f >(self.Placement().mTransform), GetData().xd0_,
          constraints, velocity, position);
    }
    if (hits) {
      TryApplyInaccuracy(mgr, projectile, target, mStart, GetData().xd0_, velocity, position);
      mVelocity = velocity;
      mGravity = GetData().xd0_;
      mTarget = position;
    } else {
      mVelocity = self.Placement().mTransform.Rotate(GetData().xa0_) * GetData().xe0_;
      mGravity = GetData().xd0_;
    }
    break;
  }
  }

  if (GetData().mProjectilePhysicsTargetCalculatedValue != 4 || !GetData().mSpreadMultiShot) {
    return;
  }
  // The others that were shot with this one go to its left and right.
  rstl::vector< TUniqueId > shots;
  projectile.FindLinkedObjects(mgr.ObjectManager(), projectile.GetMultiShotProjectilesLink(), shots);
  if (shots.empty()) {
    return;
  }
  const float distance = (mTarget - mStart).Magnitude();
  int count = 0;
  for (int i = 0; i < shots.size(); ++i) {
    const CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(shots[i]);
    if (component == nullptr || component->EntityGOC() == nullptr) {
      continue;
    }
    IProjectileGOC* const shot = NEntityUtils::ProjectileGOC(mgr, *component->EntityGOC());
    if (shot == nullptr || shot->GetCurrentTime() > 0.f) {
      continue;
    }
    float angle = float(atan(double(GetData().mMultiShotSpacing * float(count / 2 + 1) / distance)));
    if (count & 1) {
      angle = -angle;
    }
    const CVector3f velocity = CQuaternion::YawRotation(CRelAngle::FromRadians(angle)).Transform(mVelocity);
    const rstl::rc_ptr< IProjectileMotion >& motion = shot->Mover();
    if (motion.get() != nullptr && motion->GetTypedefInterfaceType() == skTargetedPhysics) {
      static_cast< CProjectileMotionTargetedPhysics& >(*motion).mVelocity = velocity;
    } else {
      CPhysicsObject* const object = shot->PhysicsGOC()->PhysicsObject(mgr);
      object->State().SetVelocity(velocity);
      object->State().SetConstantForce(mGravity * CVector3f::skDownVector * object->State().GetMass());
    }
    ++count;
  }
}

void CProjectileMotionTargetedPhysics::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  mTime += dt;
  const float x = mStart.GetX() + mTime * mVelocity.GetX();
  const float y = mStart.GetY() + mTime * mVelocity.GetY() + mTime * (mTime * (mGravity * -0.5f));
  float z = mStart.GetZ();
  if (!GetData().mIgnoreDepth) {
    z += mTime * mVelocity.GetZ();
    if (GetData().mStopAtTargetDepth) {
      z = mVelocity.GetZ() > 0.f ? CMath::FastMin(z, mTarget.GetZ()) : CMath::FastMax(z, mTarget.GetZ());
    }
  }
  projectile.PhysicsGOC()->MoveToWR_OverrideVelocity(mgr, CVector3f(x, y, z));
}

void CProjectileMotionTargetedPhysics::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionTargetedPhysics::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return false;
}

bool CProjectileMotionTargetedPhysics::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                       CDynamicActorCollisionGOC& collision,
                                                       const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionTargetedPhysics::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                                CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionTargetedPhysics::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionTargetedPhysics::IsReflectAllowed() const { return true; }

void CProjectileMotionTargetedPhysics::RequestSecondaryMotion() {}

void CProjectileMotionTargetedPhysics::TryApplyInaccuracy(CStateManager& mgr, const IProjectileGOC& projectile,
                                                          const CEntityGOC* target, const CVector3f& start,
                                                          float gravity, CVector3f& velocity, CVector3f& position) {
  if (GetData().mProjectilePhysicsTargetType != 8 || !target || !GetData().mUseOriginatorInaccuracy) {
    return;
  }
  const CGameObjectComponent* originator = mgr.ObjectManager().GetComponentById(projectile.GetOriginatorEntityId());
  if (originator && originator->EntityGOC()) {
    NProjectile::AdjustProjectileUsingOriginatorInaccuracy(mgr, *originator->EntityGOC(), start, gravity, velocity,
                                                           position);
  }
}
