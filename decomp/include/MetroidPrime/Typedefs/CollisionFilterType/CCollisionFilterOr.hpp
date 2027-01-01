#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterOr.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterOr : public ICollisionFilterType {
public:
  CCollisionFilterOr(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterOr() override;

  TYPEDEF_CLASS(CollisionFilterOr);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterOr& GetData() const { return static_cast< const SLdrCollisionFilterOr& >(*mProperties); }
};
CHECK_SIZEOF(CCollisionFilterOr, 0x18);
