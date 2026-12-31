#include "MetroidPrime/Typedefs/ObjectSelectionMethod/IObjectSelectionMethod.hpp"

#include "MetroidPrime/CEntityMP1.hpp"

IObjectSelectionMethod::IObjectSelectionMethod(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IObjectSelectionMethod::~IObjectSelectionMethod() {}

TYPEDEF_INTERFACE_SOURCE(ObjectSelectionMethod)

IObjectSelectionMethod::SSelectionResult::SSelectionResult() : mObject(kInvalidUniqueId) {}
