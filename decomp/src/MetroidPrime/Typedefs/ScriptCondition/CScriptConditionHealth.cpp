#include "MetroidPrime/Typedefs/ScriptCondition/CScriptConditionHealth.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/NDamageUtil.hpp"

CScriptConditionHealth::CScriptConditionHealth(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IScriptCondition(properties) {}

CScriptConditionHealth::~CScriptConditionHealth() {}

TYPEDEF_CLASS_SOURCE(ScriptConditionHealth, 0x11f02c93)
TYPEDEF_CLASS_BUILDS(ScriptConditionHealth, ScriptCondition)

void CScriptConditionHealth::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CScriptConditionHealth::Passes(const CStateManager& mgr, const CEntityGOC& entity, const CEntityGOC* other) const {
  const CTakeDamageGOC* damage = NDamageUtil::GetTakeDamage(mgr, entity);
  if (!damage) {
    return false;
  }
  float health = damage->GetRemainingHP(mgr);
  const int max = damage->GetMaxHP(mgr);
  if (GetData().mIsFraction) {
    health = __builtin_fabsf(float(max)) < 0.00001f ? 1.f : health * FastReciprocalF(max);
  }
  const float value = GetData().mValue;
  // The same: closer than what a float near one can tell apart.
  const auto isSame = [=] { return __builtin_fabsf(health - value) < 1.1920929e-07f; };
  switch (GetData().mRelationalOperator) { // names of the values aren't known
  case 0:
    return isSame();
  case 1:
    return !isSame();
  case 2:
    return health > value && !isSame();
  case 3:
    return health >= value || isSame();
  case 4:
    return health < value && !isSame();
  case 5:
    return health <= value || isSame();
  default:
    return false;
  }
}
