#pragma once

#include "Collision/ICollisionFilter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICollisionFilterType.hpp"
#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

// Makes the filter that decides what something collides with.
class ICollisionFilterType : public ITypedefInterface {
public:
  ICollisionFilterType(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~ICollisionFilterType() override;

  TYPEDEF_INTERFACE(CollisionFilterType);

  virtual rstl::rc_ptr< ICollisionFilter > BuildFilter() = 0;
};
CHECK_SIZEOF(ICollisionFilterType, 0x18);
