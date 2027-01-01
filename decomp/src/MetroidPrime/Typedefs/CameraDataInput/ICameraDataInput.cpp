#include "MetroidPrime/Typedefs/CameraDataInput/ICameraDataInput.hpp"

ICameraDataInput::ICameraDataInput(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ICameraDataInput::~ICameraDataInput() {}

TYPEDEF_INTERFACE_SOURCE(CameraDataInput)
