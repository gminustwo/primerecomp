#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionSpline.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"

class CProjectileMotionSpline : public IProjectileMotion {
public:
  CProjectileMotionSpline(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionSpline() override;

  TYPEDEF_CLASS(ProjectileMotionSpline);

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
  const SLdrProjectileMotionSpline& GetData() const {
    return static_cast< const SLdrProjectileMotionSpline& >(*mProperties);
  }

  float mTime;
  CTransform4f mFrom;
};
CHECK_SIZEOF(CProjectileMotionSpline, 0x50);
