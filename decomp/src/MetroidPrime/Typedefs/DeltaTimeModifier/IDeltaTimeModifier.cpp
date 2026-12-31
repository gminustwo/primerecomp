#include "MetroidPrime/Typedefs/DeltaTimeModifier/IDeltaTimeModifier.hpp"

IDeltaTimeModifier::IDeltaTimeModifier(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IDeltaTimeModifier::~IDeltaTimeModifier() {}

TYPEDEF_INTERFACE_SOURCE(DeltaTimeModifier)
