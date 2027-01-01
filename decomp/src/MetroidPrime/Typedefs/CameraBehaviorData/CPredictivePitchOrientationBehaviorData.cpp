#include "MetroidPrime/Typedefs/CameraBehaviorData/CPredictivePitchOrientationBehaviorData.hpp"

CPredictivePitchOrientationBehaviorData::CPredictivePitchOrientationBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CPredictivePitchOrientationBehaviorData::~CPredictivePitchOrientationBehaviorData() {}

TYPEDEF_CLASS_SOURCE(PredictivePitchOrientationBehaviorData, 0x2582fb17)
TYPEDEF_CLASS_BUILDS(PredictivePitchOrientationBehaviorData, CameraBehaviorData)
