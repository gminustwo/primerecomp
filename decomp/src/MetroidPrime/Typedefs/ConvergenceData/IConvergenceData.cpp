#include "MetroidPrime/Typedefs/ConvergenceData/IConvergenceData.hpp"

IConvergenceData::IConvergenceData(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IConvergenceData::~IConvergenceData() {}

TYPEDEF_INTERFACE_SOURCE(ConvergenceData)
