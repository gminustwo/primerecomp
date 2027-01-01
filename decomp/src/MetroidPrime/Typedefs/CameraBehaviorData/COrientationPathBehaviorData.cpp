#include "MetroidPrime/Typedefs/CameraBehaviorData/COrientationPathBehaviorData.hpp"

COrientationPathBehaviorData::COrientationPathBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

COrientationPathBehaviorData::~COrientationPathBehaviorData() {}

TYPEDEF_CLASS_SOURCE(OrientationPathBehaviorData, 0x44a7d1aa)
TYPEDEF_CLASS_BUILDS(OrientationPathBehaviorData, CameraBehaviorData)
