#pragma once

#include "MetroidPrime/Typedefs/ScriptCondition/IScriptCondition.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/vector.hpp"

namespace NScriptCondition {
void InitializeConditionList(CStateManager& mgr, CEntityGOC& entity,
                             rstl::vector< rstl::auto_ptr< IScriptCondition > >& conditions);
bool EvaluateConditionList(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other,
                           const rstl::vector< rstl::auto_ptr< IScriptCondition > >& conditions);
} // namespace NScriptCondition
