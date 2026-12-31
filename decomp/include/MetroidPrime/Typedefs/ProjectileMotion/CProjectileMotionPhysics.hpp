#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionPhysics.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "rstl/optional_object.hpp"

class CProjectileMotionPhysics : public IProjectileMotion {
public:
  CProjectileMotionPhysics(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionPhysics() override;

  TYPEDEF_CLASS(ProjectileMotionPhysics);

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

  // Where the linked object was the first time, or the originator without one. The game inlines it.
  inline const CVector3f& FindTarget(const IProjectileGOC& projectile, const CStateManager& mgr);

private:
  const SLdrProjectileMotionPhysics& GetData() const {
    return static_cast< const SLdrProjectileMotionPhysics& >(*mProperties);
  }

  CVector3f mStart;
  CVector3f mVelocity;
  CVector3f mDirection;
  float mTime;
  float mDepthLeft; // from 1 to 0
  float mDepthOffset;
  rstl::optional_object< CVector3f > mTarget;
};
CHECK_SIZEOF(CProjectileMotionPhysics, 0x58);
