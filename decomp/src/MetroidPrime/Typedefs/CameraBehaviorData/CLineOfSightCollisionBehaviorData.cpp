#include "MetroidPrime/Typedefs/CameraBehaviorData/CLineOfSightCollisionBehaviorData.hpp"

CLineOfSightCollisionBehaviorData::CLineOfSightCollisionBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CLineOfSightCollisionBehaviorData::~CLineOfSightCollisionBehaviorData() {}

TYPEDEF_CLASS_SOURCE(LineOfSightCollisionBehaviorData, 0x30808930)
TYPEDEF_CLASS_BUILDS(LineOfSightCollisionBehaviorData, CameraBehaviorData)
