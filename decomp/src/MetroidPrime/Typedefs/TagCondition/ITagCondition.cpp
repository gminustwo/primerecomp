#include "MetroidPrime/Typedefs/TagCondition/ITagCondition.hpp"

ITagCondition::ITagCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

ITagCondition::~ITagCondition() {}

TYPEDEF_INTERFACE_SOURCE(TagCondition)
