#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionSpline.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"

CProjectileMotionSpline::CProjectileMotionSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties), mTime(0.f), mFrom(CTransform4f::skIdentity) {}

CProjectileMotionSpline::~CProjectileMotionSpline() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionSpline, 0x2dc4d32b)
TYPEDEF_CLASS_BUILDS(ProjectileMotionSpline, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionSpline::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionSpline::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  mFrom = projectile.EntityGOC()->Placement().mTransform;
}

void CProjectileMotionSpline::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  mTime += dt;
  const float x = GetData().mXSpline.EvaluateAt(mTime, nullptr);
  const float y = GetData().mYSpline.EvaluateAt(mTime, nullptr);
  const float z = GetData().mZSpline.EvaluateAt(mTime, nullptr);
  const CVector3f offset(x, y, z);
  CVector3f position;                         // the game has nothing for other spaces either
  switch (GetData().mProjectileSplineSpace) { // names of the values aren't known
  case 0:
    position = mFrom * offset;
    break;
  case 1:
    position = offset + mFrom.GetTranslation();
    break;
  }
  projectile.PhysicsGOC()->MoveToWR_OverrideVelocity(mgr, position);
}

void CProjectileMotionSpline::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionSpline::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const { return false; }

bool CProjectileMotionSpline::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                              CDynamicActorCollisionGOC& collision,
                                              const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionSpline::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                       CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionSpline::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionSpline::IsReflectAllowed() const { return true; }

void CProjectileMotionSpline::RequestSecondaryMotion() {}
