#pragma once

#include "MetroidPrime/ScriptLoader/SLdrIDynamicPhysicsPrimitive.hpp"
#include "MetroidPrime/Typedefs/PhysicsPrimitive/IPhysicsPrimitive.hpp"

class IDynamicPhysicsPrimitive : public IPhysicsPrimitive {
public:
  IDynamicPhysicsPrimitive(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~IDynamicPhysicsPrimitive() override;

  TYPEDEF_INTERFACE(DynamicPhysicsPrimitive);
};
CHECK_SIZEOF(IDynamicPhysicsPrimitive, 0x18);
