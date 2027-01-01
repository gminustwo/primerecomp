#include "MetroidPrime/Typedefs/ProjectileMotion/CProjectileMotionWaypointFollower.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/NGameSpline.hpp"

CProjectileMotionWaypointFollower::CProjectileMotionWaypointFollower(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IProjectileMotion(properties)
, mPath(false, 1.f, CMotionSpline::ESplineType(GetData().mSplineType))
, mTime(0.f)
, mDistance(0.f) {}

CProjectileMotionWaypointFollower::~CProjectileMotionWaypointFollower() {}

TYPEDEF_CLASS_SOURCE(ProjectileMotionWaypointFollower, 0xfd6de071)
TYPEDEF_CLASS_BUILDS(ProjectileMotionWaypointFollower, ProjectileMotion)

const SLdrProjectileMotionCommonData& CProjectileMotionWaypointFollower::GetCommonMotionData() const {
  return GetData().mProjectileMotionCommonData;
}

void CProjectileMotionWaypointFollower::Init(IProjectileGOC& projectile, CStateManager& mgr) {
  rstl::vector< CVector3f > knots;
  NGameSpline::calculate_knots(mgr, projectile, projectile.GetTargetLink(), &knots, nullptr, nullptr,
                               NGameSpline::kCK_Unknown0);
  if (knots.size() >= 2) {
    mPath.Initialise(knots);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(projectile);
  }
}

void CProjectileMotionWaypointFollower::Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) {
  mTime += dt;
  mDistance += GetData().mSpline.EvaluateAt(mTime, nullptr) * dt;
  projectile.PhysicsGOC()->MoveToWR_OverrideVelocity(mgr, mPath.GetInterpolatedSplinePointByLength(mDistance));
}

void CProjectileMotionWaypointFollower::UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) {}

bool CProjectileMotionWaypointFollower::IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const {
  return false;
}

bool CProjectileMotionWaypointFollower::IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                                                        CDynamicActorCollisionGOC& collision,
                                                        const CCollisionInfoList& list) const {
  return true;
}

bool CProjectileMotionWaypointFollower::DoBounce(CStateManager& mgr, IProjectileGOC& projectile,
                                                 CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) {
  return false;
}

void CProjectileMotionWaypointFollower::OnBounce(IProjectileGOC& projectile, CStateManager& mgr) {}

bool CProjectileMotionWaypointFollower::IsReflectAllowed() const { return true; }

void CProjectileMotionWaypointFollower::RequestSecondaryMotion() {}
