#include "MetroidPrime/Typedefs/CameraBehaviorData/CCollisionBehaviorData.hpp"

CCollisionBehaviorData::CCollisionBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CCollisionBehaviorData::~CCollisionBehaviorData() {}

TYPEDEF_CLASS_SOURCE(CollisionBehaviorData, 0x3a66469e)
TYPEDEF_CLASS_BUILDS(CollisionBehaviorData, CameraBehaviorData)
