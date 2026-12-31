#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTargetedSpline.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"

class CEntityGOC;

class CProjectileMotionTargetedSpline : public IProjectileMotion {
public:
  CProjectileMotionTargetedSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionTargetedSpline() override;

  TYPEDEF_CLASS(ProjectileMotionTargetedSpline);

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

  CVector3f GetTargetAimPosition(const CStateManager& mgr, const CEntityGOC& target) const;

private:
  const SLdrProjectileMotionTargetedSpline& GetData() const {
    return static_cast< const SLdrProjectileMotionTargetedSpline& >(*mProperties);
  }

  CVector3f mStart;
  CVector3f mTarget;
  float mTime;
  float mRate;
};
CHECK_SIZEOF(CProjectileMotionTargetedSpline, 0x38);
