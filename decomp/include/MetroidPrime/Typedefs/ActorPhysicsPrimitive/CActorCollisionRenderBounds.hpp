#pragma once

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionRenderBounds.hpp"
#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"

class CActorCollisionRenderBounds : public IActorPhysicsPrimitive {
public:
  CActorCollisionRenderBounds(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorCollisionRenderBounds() override;

  TYPEDEF_CLASS(ActorCollisionRenderBounds);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;
  CCollisionMaterial GetDefaultCollisionMaterial() const override;
  CCollisionMaterial GetSurfaceMaterialUnion(const CCollisionMaterial& material) const override;
  CCollisionMaterial GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const override;
};
CHECK_SIZEOF(CActorCollisionRenderBounds, 0x18);
