#pragma once

#include "Kyoto/Math/CMotionSpline.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionWaypointFollower.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"

class CProjectileMotionWaypointFollower : public IProjectileMotion {
public:
  CProjectileMotionWaypointFollower(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionWaypointFollower() override;

  TYPEDEF_CLASS(ProjectileMotionWaypointFollower);

  const SLdrProjectileMotionCommonData& GetCommonMotionData() const override;
  void Init(IProjectileGOC& projectile, CStateManager& mgr) override;
  void Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) override;
  void UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) override;
  bool IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const override;
  bool IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile, CDynamicActorCollisionGOC& collision,
                       const CCollisionInfoList& list) const override;
  bool DoBounce(CStateManager& mgr, IProjectileGOC& projectile, CDynamicActorCollisionGOC& collision,
                const CCollisionInfoList& list) override;
  void OnBounce(IProjectileGOC& projectile, CStateManager& mgr) override;
  bool IsReflectAllowed() const override;
  void RequestSecondaryMotion() override;

private:
  const SLdrProjectileMotionWaypointFollower& GetData() const {
    return static_cast< const SLdrProjectileMotionWaypointFollower& >(*mProperties);
  }

  CMotionSpline mPath;
  float mTime;
  float mDistance;
};
CHECK_SIZEOF(CProjectileMotionWaypointFollower, 0xe8);
