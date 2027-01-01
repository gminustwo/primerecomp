#include "MetroidPrime/Typedefs/TargetPriorityCriterion/ITargetPriorityCriterion.hpp"

ITargetPriorityCriterion::ITargetPriorityCriterion(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ITargetPriorityCriterion::~ITargetPriorityCriterion() {}

TYPEDEF_INTERFACE_SOURCE(TargetPriorityCriterion)
