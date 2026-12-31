#pragma once

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionAABox.hpp"
#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"

class CActorCollisionAABox : public IActorPhysicsPrimitive {
public:
  CActorCollisionAABox(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorCollisionAABox() override;

  TYPEDEF_CLASS(ActorCollisionAABox);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;
  CCollisionMaterial GetDefaultCollisionMaterial() const override;
  CCollisionMaterial GetSurfaceMaterialUnion(const CCollisionMaterial& material) const override;
  CCollisionMaterial GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const override;

private:
  const SLdrActorCollisionAABox& GetData() const { return static_cast< const SLdrActorCollisionAABox& >(*mProperties); }
};
CHECK_SIZEOF(CActorCollisionAABox, 0x18);
