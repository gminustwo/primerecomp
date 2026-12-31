#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterInclude.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterInclude : public ICollisionFilterType {
public:
  CCollisionFilterInclude(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterInclude() override;

  TYPEDEF_CLASS(CollisionFilterInclude);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterInclude& GetData() const {
    return static_cast< const SLdrCollisionFilterInclude& >(*mProperties);
  }
};
CHECK_SIZEOF(CCollisionFilterInclude, 0x18);
