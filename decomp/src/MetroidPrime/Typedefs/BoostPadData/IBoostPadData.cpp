#include "MetroidPrime/Typedefs/BoostPadData/IBoostPadData.hpp"

IBoostPadData::IBoostPadData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IBoostPadData::~IBoostPadData() {}

TYPEDEF_INTERFACE_SOURCE(BoostPadData)
