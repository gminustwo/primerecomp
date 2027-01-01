#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterOrientation.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterOrientation : public ICollisionFilterType {
public:
  CCollisionFilterOrientation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterOrientation() override;

  TYPEDEF_CLASS(CollisionFilterOrientation);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterOrientation& GetData() const {
    return static_cast< const SLdrCollisionFilterOrientation& >(*mProperties);
  }
};
CHECK_SIZEOF(CCollisionFilterOrientation, 0x18);
