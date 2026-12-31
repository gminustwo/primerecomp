#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"

class CEntityGOC;
class CStateManager;
class ICreatureCondition;

namespace NCreatureConditionUtils {
// Against the entity's target; either can be asked about as if it were somewhere else.
bool CheckCreatureCondition(const CStateManager& mgr, const ICreatureCondition& condition, const CEntityGOC& entity,
                            rstl::optional_object< CTransform4f > transform,
                            rstl::optional_object< CTransform4f > targetTransform);
bool CheckCreatureCondition(const CStateManager& mgr, const ICreatureCondition& condition, const CEntityGOC& entity,
                            const CEntityGOC* target, rstl::optional_object< CTransform4f > transform,
                            rstl::optional_object< CTransform4f > targetTransform);
void InitializeConditionList(CStateManager& mgr, CEntityGOC& entity,
                             rstl::vector< rstl::auto_ptr< ICreatureCondition > >& conditions);
} // namespace NCreatureConditionUtils
