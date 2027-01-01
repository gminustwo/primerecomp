#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIActorPhysicsPrimitive.hpp"
#include "MetroidPrime/Typedefs/PhysicsPrimitive/IPhysicsPrimitive.hpp"

class IActorPhysicsPrimitive : public IPhysicsPrimitive {
public:
  IActorPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IActorPhysicsPrimitive() override;

  TYPEDEF_INTERFACE(ActorPhysicsPrimitive);

  virtual CCollisionMaterial GetDefaultCollisionMaterial() const = 0;
  // What all of its surfaces together have, added to or instead of what is given.
  virtual CCollisionMaterial GetSurfaceMaterialUnion(const CCollisionMaterial& material) const = 0;
  // What each of its surfaces has.
  virtual CCollisionMaterial GetSurfaceMaterialIntersection(const CCollisionMaterial& material) const = 0;
};
CHECK_SIZEOF(IActorPhysicsPrimitive, 0x18);
