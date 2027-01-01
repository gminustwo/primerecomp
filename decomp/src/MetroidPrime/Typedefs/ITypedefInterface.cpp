#include "MetroidPrime/Typedefs/ITypedefInterface.hpp"

ITypedefInterface::ITypedefInterface(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: mProperties(properties) {}

ITypedefInterface::~ITypedefInterface() {}
