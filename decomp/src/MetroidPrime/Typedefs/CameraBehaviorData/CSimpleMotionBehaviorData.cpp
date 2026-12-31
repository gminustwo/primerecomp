#include "MetroidPrime/Typedefs/CameraBehaviorData/CSimpleMotionBehaviorData.hpp"

CSimpleMotionBehaviorData::CSimpleMotionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CSimpleMotionBehaviorData::~CSimpleMotionBehaviorData() {}

TYPEDEF_CLASS_SOURCE(SimpleMotionBehaviorData, 0xbb84c366)
TYPEDEF_CLASS_BUILDS(SimpleMotionBehaviorData, CameraBehaviorData)
