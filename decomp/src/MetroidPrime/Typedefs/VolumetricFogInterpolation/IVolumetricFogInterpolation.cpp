#include "MetroidPrime/Typedefs/VolumetricFogInterpolation/IVolumetricFogInterpolation.hpp"

IVolumetricFogInterpolation::IVolumetricFogInterpolation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IVolumetricFogInterpolation::~IVolumetricFogInterpolation() {}

TYPEDEF_INTERFACE_SOURCE(VolumetricFogInterpolation)
