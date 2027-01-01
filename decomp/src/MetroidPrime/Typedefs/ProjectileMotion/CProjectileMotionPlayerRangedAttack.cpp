#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionPlayerRangedAttack.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NGOCUtils.hpp"

CProjectileMotionPlayerRangedAttack::CProjectileMotionPlayerRangedAttack(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties) {}

CProjectileMotionPlayerRangedAttack::~CProjectileMotionPlayerRangedAttack() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionPlayerRangedAttack, 0x5587fd5c)
TYPEDEF_CLASS_BUILDS(ProjectileMotionPlayerRangedAttack, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionPlayerRangedAttack::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionPlayerRangedAttack::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  if (!NGOCUtils::IsPlayer(projectile.GetOriginatorEntityId(), mgr)) {
    return;
  }
  // All the way from one to the other.
  const float impulse = GetData().mMinImpulse + (GetData().mMaxImpulse - GetData().mMinImpulse);
  mImpulse = projectile.EntityGOC()->Placement().mTransform.GetColumn(2) * impulse;
}

void CProjectileMotionPlayerRangedAttack::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  if (!mImpulse.valid()) {
    return;
  }
  if (CPhysicsObject* object = projectile.PhysicsGOC()->PhysicsObject(mgr)) {
    object->State().AddImpulse(*mImpulse);
  }
  mImpulse.clear();
}

void CProjectileMotionPlayerRangedAttack::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {
}

bool CProjectileMotionPlayerRangedAttack::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return false;
}

bool CProjectileMotionPlayerRangedAttack::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                          CDynamicActorCollisionGOC& collision,
                                                          const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionPlayerRangedAttack::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                                   CDynamicActorCollisionGOC& collision,
                                                   const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionPlayerRangedAttack::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionPlayerRangedAttack::IsReflectAllowed() const { return true; }

void CProjectileMotionPlayerRangedAttack::RequestSecondaryMotion() {}
