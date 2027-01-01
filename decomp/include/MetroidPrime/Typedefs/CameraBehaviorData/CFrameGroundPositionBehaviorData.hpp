#pragma once

#include "MetroidPrime/ScriptLoader/SLdrFrameGroundPositionBehaviorData.hpp"
#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

class CFrameGroundPositionBehaviorData : public ICameraBehaviorData {
public:
  CFrameGroundPositionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CFrameGroundPositionBehaviorData() override;

  TYPEDEF_CLASS(FrameGroundPositionBehaviorData);

  const SLdrFrameGroundPositionBehaviorData& GetData() const {
    return static_cast< const SLdrFrameGroundPositionBehaviorData& >(*mProperties);
  }
};
CHECK_SIZEOF(CFrameGroundPositionBehaviorData, 0x18);
