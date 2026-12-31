#include "MetroidPrime/Typedefs/CameraBehaviorData/CDetectTargetInCombatBehaviorData.hpp"

CDetectTargetInCombatBehaviorData::CDetectTargetInCombatBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CDetectTargetInCombatBehaviorData::~CDetectTargetInCombatBehaviorData() {}

TYPEDEF_CLASS_SOURCE(DetectTargetInCombatBehaviorData, 0x5dc84558)
TYPEDEF_CLASS_BUILDS(DetectTargetInCombatBehaviorData, CameraBehaviorData)
