#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

class CCollisionInfo;
class CCollisionInfoList;
class CDynamicActorCollisionGOC;
class CStateManager;
class IProjectileGOC;
struct SLdrProjectileMotionCommonData;

// How a projectile flies.
class IProjectileMotion : public ITypedefInterface {
public:
  IProjectileMotion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IProjectileMotion() override;

  TYPEDEF_INTERFACE(ProjectileMotion);

  virtual const SLdrProjectileMotionCommonData& GetCommonMotionData() const = 0;
  virtual void Init(IProjectileGOC& projectile, CStateManager& mgr) = 0;
  virtual void Think(IProjectileGOC& projectile, float dt, CStateManager& mgr) = 0;
  virtual void UpdateEffect(const CStateManager& mgr, IProjectileGOC& projectile, float dt) = 0;
  virtual bool IsDone(const CStateManager& mgr, const IProjectileGOC& projectile) const = 0;
  virtual bool FiltersCollisions() const;
  virtual bool CollisionResultCallback(const CStateManager& mgr, const IProjectileGOC& projectile,
                                       const CCollisionInfoList& list, const CCollisionInfo& info);
  virtual bool IsBounceAllowed(const CStateManager& mgr, const IProjectileGOC& projectile,
                               CDynamicActorCollisionGOC& collision, const CCollisionInfoList& list) const = 0;
  virtual bool DoBounce(CStateManager& mgr, IProjectileGOC& projectile, CDynamicActorCollisionGOC& collision,
                        const CCollisionInfoList& list) = 0;
  virtual void OnBounce(IProjectileGOC& projectile, CStateManager& mgr) = 0;
  virtual bool IsReflectAllowed() const = 0;
  virtual void RequestSecondaryMotion() = 0;
};
CHECK_SIZEOF(IProjectileMotion, 0x18);
