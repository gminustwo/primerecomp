#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPerformanceTestPathCameraMP1BehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CPerformanceTestPathCameraMP1BehaviorData : public ICameraBehaviorData {
public:
  CPerformanceTestPathCameraMP1BehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPerformanceTestPathCameraMP1BehaviorData() override;

  TYPEDEF_CLASS(PerformanceTestPathCameraMP1BehaviorData);

  const SLdrPerformanceTestPathCameraMP1BehaviorData& GetData() const {
    return static_cast< const SLdrPerformanceTestPathCameraMP1BehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CPerformanceTestPathCameraMP1BehaviorData, 0x18);
