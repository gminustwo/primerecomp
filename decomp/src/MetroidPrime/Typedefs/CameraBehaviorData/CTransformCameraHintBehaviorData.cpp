#include "MetroidPrime/Typedefs/CameraBehaviorData/CTransformCameraHintBehaviorData.hpp"

CTransformCameraHintBehaviorData::CTransformCameraHintBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CTransformCameraHintBehaviorData::~CTransformCameraHintBehaviorData() {}

TYPEDEF_CLASS_SOURCE(TransformCameraHintBehaviorData, 0x74f8410a)
TYPEDEF_CLASS_BUILDS(TransformCameraHintBehaviorData, CameraBehaviorData)
