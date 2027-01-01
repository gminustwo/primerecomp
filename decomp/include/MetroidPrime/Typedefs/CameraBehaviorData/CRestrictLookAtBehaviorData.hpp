#pragma once

#include "MetroidPrime/ScriptLoader/SLdrRestrictLookAtBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CRestrictLookAtBehaviorData : public ICameraBehaviorData {
public:
  CRestrictLookAtBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CRestrictLookAtBehaviorData() override;

  TYPEDEF_CLASS(RestrictLookAtBehaviorData);

  const SLdrRestrictLookAtBehaviorData& GetData() const {
    return static_cast< const SLdrRestrictLookAtBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CRestrictLookAtBehaviorData, 0x18);
