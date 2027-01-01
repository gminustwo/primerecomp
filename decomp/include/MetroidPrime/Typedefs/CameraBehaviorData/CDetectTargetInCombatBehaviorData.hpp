#pragma once

#include "MetroidPrime/ScriptLoader/SLdrDetectTargetInCombatBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CDetectTargetInCombatBehaviorData : public ICameraBehaviorData {
public:
  CDetectTargetInCombatBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CDetectTargetInCombatBehaviorData() override;

  TYPEDEF_CLASS(DetectTargetInCombatBehaviorData);

  const SLdrDetectTargetInCombatBehaviorData& GetData() const {
    return static_cast< const SLdrDetectTargetInCombatBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CDetectTargetInCombatBehaviorData, 0x18);
