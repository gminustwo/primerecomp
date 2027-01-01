#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterAnd.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterAnd : public ICollisionFilterType {
public:
  CCollisionFilterAnd(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterAnd() override;

  TYPEDEF_CLASS(CollisionFilterAnd);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterAnd& GetData() const { return static_cast< const SLdrCollisionFilterAnd& >(*mProperties); }
};
CHECK_SIZEOF(CCollisionFilterAnd, 0x18);
