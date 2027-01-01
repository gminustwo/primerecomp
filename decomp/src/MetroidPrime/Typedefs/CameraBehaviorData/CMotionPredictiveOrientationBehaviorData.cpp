#include "MetroidPrime/Typedefs/CameraBehaviorData/CMotionPredictiveOrientationBehaviorData.hpp"

CMotionPredictiveOrientationBehaviorData::CMotionPredictiveOrientationBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CMotionPredictiveOrientationBehaviorData::~CMotionPredictiveOrientationBehaviorData() {}

TYPEDEF_CLASS_SOURCE(MotionPredictiveOrientationBehaviorData, 0x1e855696)
TYPEDEF_CLASS_BUILDS(MotionPredictiveOrientationBehaviorData, CameraBehaviorData)
