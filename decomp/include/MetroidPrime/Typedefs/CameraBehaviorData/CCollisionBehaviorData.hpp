#pragma once

#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CCollisionBehaviorData : public ICameraBehaviorData {
public:
  CCollisionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CCollisionBehaviorData() override;

  TYPEDEF_CLASS(CollisionBehaviorData);

  const SLdrCollisionBehaviorData& GetData() const {
    return static_cast< const SLdrCollisionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CCollisionBehaviorData, 0x18);
