#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTargetedPhysics.hpp"
#include "MetroidPrime/Typedefs/AimTargeting/IAimTargeting.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "rstl/auto_ptr.hpp"

class CEntityGOC;

class CProjectileMotionTargetedPhysics : public IProjectileMotion {
public:
  CProjectileMotionTargetedPhysics(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionTargetedPhysics() override;

  TYPEDEF_CLASS(ProjectileMotionTargetedPhysics);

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

  void TryApplyInaccuracy(CStateManager& mgr, const IProjectileGOC& projectile, const CEntityGOC* target,
                          const CVector3f& start, float gravity, CVector3f& velocity, CVector3f& position);

private:
  const SLdrProjectileMotionTargetedPhysics& GetData() const {
    return static_cast< const SLdrProjectileMotionTargetedPhysics& >(*mProperties);
  }

  rstl::auto_ptr< IAimTargeting > mAimTargeting;
  CVector3f mStart;
  CVector3f mVelocity;
  CVector3f mTarget;
  float mGravity;
  float mTime;
};
CHECK_SIZEOF(CProjectileMotionTargetedPhysics, 0x58);
