#pragma once

#include "MetroidPrime/ScriptLoader/SLdrColliderPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CColliderPositionBehaviorData : public ICameraBehaviorData {
public:
  CColliderPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CColliderPositionBehaviorData() override;

  TYPEDEF_CLASS(ColliderPositionBehaviorData);

  const SLdrColliderPositionBehaviorData& GetData() const {
    return static_cast< const SLdrColliderPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CColliderPositionBehaviorData, 0x18);
