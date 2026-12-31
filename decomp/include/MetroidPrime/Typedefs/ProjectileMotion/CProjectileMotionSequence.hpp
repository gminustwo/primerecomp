#pragma once

#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionSequence.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"

class CProjectileMotionSequence : public IProjectileMotion {
public:
  CProjectileMotionSequence(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionSequence() override;

  TYPEDEF_CLASS(ProjectileMotionSequence);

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

  void AdvanceMotionTypeInSequence(IProjectileGOC& projectile, CStateManager& mgr);

private:
  const SLdrProjectileMotionSequence& GetData() const {
    return static_cast< const SLdrProjectileMotionSequence& >(*mProperties);
  }

  rstl::vector< rstl::rc_ptr< IProjectileMotion > > mMotions;
  int mCurrent;
};
CHECK_SIZEOF(CProjectileMotionSequence, 0x30);
