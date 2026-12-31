#include "MetroidPrime/Typedefs/PhaseCombinatorOperation/IPhaseCombinatorOperation.hpp"

IPhaseCombinatorOperation::IPhaseCombinatorOperation(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IPhaseCombinatorOperation::~IPhaseCombinatorOperation() {}

TYPEDEF_INTERFACE_SOURCE(PhaseCombinatorOperation)
