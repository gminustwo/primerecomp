#include "MetroidPrime/Typedefs/AnimationGridDriver/IAnimationGridDriver.hpp"

IAnimationGridDriver::IAnimationGridDriver(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IAnimationGridDriver::~IAnimationGridDriver() {}

TYPEDEF_INTERFACE_SOURCE(AnimationGridDriver)
