#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIPhysicsPrimitive.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"
#include "rstl/rc_ptr.hpp"

class CCollidableObject;
class CGameObjectComponent;
class CStateManager;

// The shape a component collides with.
class IPhysicsPrimitive : public ITypedefInterface {
public:
  IPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IPhysicsPrimitive() override;

  TYPEDEF_INTERFACE(PhysicsPrimitive);

  virtual void Initialize(const CStateManager& mgr, const CGameObjectComponent& component) = 0;
  virtual rstl::rc_ptr< CCollidableObject > BuildCollidableObject(const CStateManager& mgr,
                                                                  const CGameObjectComponent& component) const = 0;
};
CHECK_SIZEOF(IPhysicsPrimitive, 0x18);
