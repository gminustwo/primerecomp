#pragma once

#include "MetroidPrime/ScriptLoader/SLdrActorCollisionCapsule.hpp"
#include "MetroidPrime/Typedefs/ActorPhysicsPrimitive/IActorPhysicsPrimitive.hpp"

class CActorCollisionCapsule : public IActorPhysicsPrimitive {
public:
  CActorCollisionCapsule(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CActorCollisionCapsule() override;

  TYPEDEF_CLASS(ActorCollisionCapsule);

  void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) override;
  rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                          const CGameObjectComponent& component) const override;
  CCollisionMaterial GetDefaultCollisionMaterial() const override;
  CCollisionMaterial GetSurfaceMaterialUnion(const CCollisionMaterial& material) const override;
  CCollisionMaterial GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const override;

private:
  const SLdrActorCollisionCapsule& GetData() const {
    return static_cast< const SLdrActorCollisionCapsule& >(*mProperties);
  }
};
CHECK_SIZEOF(CActorCollisionCapsule, 0x18);
