#include "MetroidPrime/Typedefs/CameraBehaviorData/CFrameGroundPositionBehaviorData.hpp"

CFrameGroundPositionBehaviorData::CFrameGroundPositionBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CFrameGroundPositionBehaviorData::~CFrameGroundPositionBehaviorData() {}

TYPEDEF_CLASS_SOURCE(FrameGroundPositionBehaviorData, 0xaf1299bd)
TYPEDEF_CLASS_BUILDS(FrameGroundPositionBehaviorData, CameraBehaviorData)
