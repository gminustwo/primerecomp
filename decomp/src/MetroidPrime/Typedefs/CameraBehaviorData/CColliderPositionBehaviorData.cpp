#include "MetroidPrime/Typedefs/CameraBehaviorData/CColliderPositionBehaviorData.hpp"

CColliderPositionBehaviorData::CColliderPositionBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CColliderPositionBehaviorData::~CColliderPositionBehaviorData() {}

TYPEDEF_CLASS_SOURCE(ColliderPositionBehaviorData, 0xf3657a44)
TYPEDEF_CLASS_BUILDS(ColliderPositionBehaviorData, CameraBehaviorData)
