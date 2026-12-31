#include "MetroidPrime/Typedefs/DebugMenuData/IDebugMenuData.hpp"

IDebugMenuData::IDebugMenuData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IDebugMenuData::~IDebugMenuData() {}

TYPEDEF_INTERFACE_SOURCE(DebugMenuData)
