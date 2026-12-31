#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionPlayerRangedAttack.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "rstl/optional_object.hpp"

class CProjectileMotionPlayerRangedAttack : public IProjectileMotion {
public:
  CProjectileMotionPlayerRangedAttack(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionPlayerRangedAttack() override;

  TYPEDEF_CLASS(ProjectileMotionPlayerRangedAttack);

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
  const SLdrProjectileMotionPlayerRangedAttack& GetData() const {
    return static_cast< const SLdrProjectileMotionPlayerRangedAttack& >(*mProperties);
  }

  rstl::optional_object< CVector3f > mImpulse; // until it is given
};
CHECK_SIZEOF(CProjectileMotionPlayerRangedAttack, 0x28);
