#include "MetroidPrime/Typedefs/CameraBehaviorData/CFirstPersonFreeBehaviorData.hpp"

CFirstPersonFreeBehaviorData::CFirstPersonFreeBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CFirstPersonFreeBehaviorData::~CFirstPersonFreeBehaviorData() {}

TYPEDEF_CLASS_SOURCE(FirstPersonFreeBehaviorData, 0xfc991ffc)
TYPEDEF_CLASS_BUILDS(FirstPersonFreeBehaviorData, CameraBehaviorData)
