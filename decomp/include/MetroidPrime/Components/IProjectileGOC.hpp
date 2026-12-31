#pragma once

#include "MetroidPrime/Components/Component.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CApplyDamageGOC;
class CCollisionMaterial;
class CDamageInfo;
class CDynamicActorCollisionGOC;
class IProjectileMotion;

namespace NProjectile {
enum EOriginatorVelocityOptions : int;
enum EProjectileCollisionEntityTypeFilter : int;
} // namespace NProjectile

class IProjectileGOC : public CGameObjectComponent {
public:
  typedef rstl::growable_reserved_vector< TUniqueId, 32 > SDamagedEntities;

  inline IProjectileGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}
  ~IProjectileGOC() override;
  EComponentInterfaceType GetInterfaceType() const override;

  virtual const CDynamicActorCollisionGOC* GetPhysicsGOC() const = 0;
  virtual CDynamicActorCollisionGOC* PhysicsGOC() = 0;
  virtual void ClearMover() = 0;
  virtual rstl::rc_ptr< IProjectileMotion >& Mover() = 0;
  virtual const rstl::rc_ptr< IProjectileMotion >& GetMover() const = 0;
  virtual void AddIgnoreId(TUniqueId id) = 0;
  virtual bool IsIgnoringEntity(TUniqueId id) const = 0;
  virtual void ApplyDamage(CStateManager& mgr, TUniqueId id) = 0;
  virtual const SDamagedEntities& GetDamagedEntities() const = 0;
  virtual SDamagedEntities& DamagedEntities() = 0;
  virtual void Explode(CStateManager& mgr) = 0;
  virtual void EnteredLiquid(CStateManager& mgr, TUniqueId liquid) = 0;
  virtual CVector3f GetOriginatorVelocity(NProjectile::EOriginatorVelocityOptions options,
                                          CVector3f direction) const = 0;
  virtual CVector3f GetLinkedObjectVelocity(NProjectile::EOriginatorVelocityOptions options,
                                            CVector3f direction) const = 0;
  virtual TUniqueId GetOriginatorEntityId() const = 0;
  virtual const CVector3f& GetOriginatorPositionWR() const = 0;
  virtual const CTransform4f& GetOriginatorRotation() const = 0;
  virtual const CDamageInfo* GetDamageInfo() const = 0;
  virtual const CApplyDamageGOC* GetTouchDamageGOC(const CStateManager& mgr) const = 0;
  virtual CApplyDamageGOC* TouchDamageGOC(CStateManager& mgr) = 0;
  virtual void Crash(CStateManager& mgr, TUniqueId id, const CCollisionMaterial* material,
                     rstl::optional_object< CTransform4f > xf, NProjectile::EProjectileCollisionEntityTypeFilter filter,
                     rstl::optional_object< CVector3f > point, rstl::optional_object< CUnitVector3f > normal) = 0;
  virtual NScriptMsg::EScriptLink GetTargetLink() const = 0;
  virtual NScriptMsg::EScriptLink GetMultiShotProjectilesLink() const = 0;
  virtual float GetCurrentTime() const = 0;
  virtual void SetRemainingLifetime(float time) = 0;
  virtual bool CanBeEvaded() const = 0;
  virtual bool IsWaitingForEndOfFlightEffect() const = 0;
  virtual void EnableAutoRotation(bool enable) = 0;

  // The lists of the objects name it, and the name is the game's.
  rstl::intrusive_list_hook< IProjectileGOC, 0, true > mLinkProjectile;
};
