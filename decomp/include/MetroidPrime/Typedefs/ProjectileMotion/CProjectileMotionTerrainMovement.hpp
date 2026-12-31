#pragma once

#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CTerrainAlignment.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionTerrainMovement.hpp"
#include "MetroidPrime/Typedefs/ProjectileMotion/IProjectileMotion.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"

class CProjectileMotionTerrainMovement : public IProjectileMotion {
public:
  CProjectileMotionTerrainMovement(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CProjectileMotionTerrainMovement() override;

  TYPEDEF_CLASS(ProjectileMotionTerrainMovement);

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

  void CreateTerrainAlignment();

private:
  const SLdrProjectileMotionTerrainMovement& GetData() const {
    return static_cast< const SLdrProjectileMotionTerrainMovement& >(*mProperties);
  }

  rstl::single_ptr< CTerrainAlignment > mAlignment;
  rstl::rc_ptr< ICollisionFilter > mFilter;
  CVector3f mVelocity;
  TPhysicsObjectId mTerrain; // the ground it was on first: it moves with it
  float mBottomOffset;
  bool mOnGround;
};
CHECK_SIZEOF(CProjectileMotionTerrainMovement, 0x48);
