#include "MetroidPrime/Typedefs/CameraBehaviorData/CAdoptCameraStateBehaviorData.hpp"

CAdoptCameraStateBehaviorData::CAdoptCameraStateBehaviorData(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICameraBehaviorData(properties) {}

CAdoptCameraStateBehaviorData::~CAdoptCameraStateBehaviorData() {}

TYPEDEF_CLASS_SOURCE(AdoptCameraStateBehaviorData, 0x061b8fb8)
TYPEDEF_CLASS_BUILDS(AdoptCameraStateBehaviorData, CameraBehaviorData)
