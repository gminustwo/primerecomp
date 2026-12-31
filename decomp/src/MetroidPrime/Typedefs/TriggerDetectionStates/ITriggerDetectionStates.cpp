#include "MetroidPrime/Typedefs/TriggerDetectionStates/ITriggerDetectionStates.hpp"

ITriggerDetectionStates::ITriggerDetectionStates(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ITriggerDetectionStates::~ITriggerDetectionStates() {}

TYPEDEF_INTERFACE_SOURCE(TriggerDetectionStates)
