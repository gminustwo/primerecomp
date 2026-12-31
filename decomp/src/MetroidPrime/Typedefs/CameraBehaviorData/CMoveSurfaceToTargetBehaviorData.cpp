#include "MetroidPrime/Typedefs/CameraBehaviorData/CMoveSurfaceToTargetBehaviorData.hpp"

CMoveSurfaceToTargetBehaviorData::CMoveSurfaceToTargetBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CMoveSurfaceToTargetBehaviorData::~CMoveSurfaceToTargetBehaviorData() {}

TYPEDEF_CLASS_SOURCE(MoveSurfaceToTargetBehaviorData, 0x5791540c)
TYPEDEF_CLASS_BUILDS(MoveSurfaceToTargetBehaviorData, CameraBehaviorData)
