#include "MetroidPrime/Typedefs/CameraBehaviorData/CCombatPredictiveOrientationBehaviorData.hpp"

CCombatPredictiveOrientationBehaviorData::CCombatPredictiveOrientationBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties)
, mData(static_cast< const SLdrCombatPredictiveOrientationBehaviorData* >(properties.get())) {}

CCombatPredictiveOrientationBehaviorData::~CCombatPredictiveOrientationBehaviorData() {}

TYPEDEF_CLASS_SOURCE(CombatPredictiveOrientationBehaviorData, 0x993b065d)
TYPEDEF_CLASS_BUILDS(CombatPredictiveOrientationBehaviorData, CameraBehaviorData)
