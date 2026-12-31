#include "MetroidPrime/Typedefs/CameraBehaviorData/CResetDetectionCameraBehaviorData.hpp"

CResetDetectionCameraBehaviorData::CResetDetectionCameraBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CResetDetectionCameraBehaviorData::~CResetDetectionCameraBehaviorData() {}

TYPEDEF_CLASS_SOURCE(ResetDetectionCameraBehaviorData, 0x28c6d69a)
TYPEDEF_CLASS_BUILDS(ResetDetectionCameraBehaviorData, CameraBehaviorData)
