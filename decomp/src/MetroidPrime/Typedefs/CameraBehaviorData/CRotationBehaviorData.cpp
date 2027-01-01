#include "MetroidPrime/Typedefs/CameraBehaviorData/CRotationBehaviorData.hpp"

CRotationBehaviorData::CRotationBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CRotationBehaviorData::~CRotationBehaviorData() {}

TYPEDEF_CLASS_SOURCE(RotationBehaviorData, 0x99a5de2a)
TYPEDEF_CLASS_BUILDS(RotationBehaviorData, CameraBehaviorData)
