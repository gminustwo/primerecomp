#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"

IScriptCondition::IScriptCondition(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITypedefInterface(properties) {}

IScriptCondition::~IScriptCondition() {}

TYPEDEF_INTERFACE_SOURCE(ScriptCondition)
