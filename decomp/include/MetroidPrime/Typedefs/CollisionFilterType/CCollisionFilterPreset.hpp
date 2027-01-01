#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionFilterPreset.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

class CCollisionFilterPreset : public ICollisionFilterType {
public:
  CCollisionFilterPreset(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionFilterPreset() override;

  TYPEDEF_CLASS(CollisionFilterPreset);

  rstl::rc_ptr< ICollisionFilter > BuildFilter() override;

private:
  const SLdrCollisionFilterPreset& GetData() const {
    return static_cast< const SLdrCollisionFilterPreset& >(*mProperties);
  }
};
CHECK_SIZEOF(CCollisionFilterPreset, 0x18);
