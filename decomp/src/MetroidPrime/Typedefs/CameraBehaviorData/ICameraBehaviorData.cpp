#include "MetroidPrime/Typedefs/CameraBehaviorData/ICameraBehaviorData.hpp"

ICameraBehaviorData::ICameraBehaviorData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICameraBehaviorData::~ICameraBehaviorData() {}

TYPEDEF_INTERFACE_SOURCE(CameraBehaviorData)
