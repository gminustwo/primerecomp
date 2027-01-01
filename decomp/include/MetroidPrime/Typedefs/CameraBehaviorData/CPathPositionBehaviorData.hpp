#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPathPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPathPositionBehaviorData : public ICameraBehaviorData {
public:
  CPathPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPathPositionBehaviorData() override;

  TYPEDEF_CLASS(PathPositionBehaviorData);

  const SLdrPathPositionBehaviorData& GetData() const {
    return static_cast< const SLdrPathPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CPathPositionBehaviorData, 0x18);
