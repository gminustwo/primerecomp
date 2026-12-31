#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterExclude.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterExclude : public ICollisionFilterType {
public:
  CCollisionFilterExclude(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterExclude() override;

  TYPEDEF_CLASS(CollisionFilterExclude);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterExclude& GetData() const {
    return static_cast< const SLdrCollisionFilterExclude& >(*mProperties);
  }
};
CHECK_SIZEOF(CCollisionFilterExclude, 0x18);
