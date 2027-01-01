#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionLineOfSight.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"

CScriptConditionLineOfSight::CScriptConditionLineOfSight(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {}

CScriptConditionLineOfSight::~CScriptConditionLineOfSight() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionLineOfSight, 0xe6c4cfea)
TYPEDEF_CLASS_BUILDS(ScriptConditionLineOfSight, ScriptCondition)

void CScriptConditionLineOfSight::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CScriptConditionLineOfSight::Passes(const CStateManager& mgr, const CEntityGOC& entity,
                                         const CEntityGOC* other) const {
  if (!other) {
    return false;
  }
  const TUniqueId id = entity.GetFirstComponentByComponentType(EGOComponentType(0xb1a9eced)); // CLineOfSightGOC
  if (id == kInvalidUniqueId) {
    return false;
  }
  const CGameObjectComponent* component = const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id);
  if (!component) {
    return false;
  }
  return static_cast< const CLineOfSightGOC* >(component)->GetTimeWithLineOfSight(other->GetUniqueId()) >=
         GetData().mMinTime;
}
