#include "MetroidPrime/Typedefs/AttackManagerScoringCriterion/CAttackManagerTimeSinceLastAction.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/NCreatureAction.hpp"

CAttackManagerTimeSinceLastAction::CAttackManagerTimeSinceLastAction(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IAttackManagerScoringCriterion(properties) {}

CAttackManagerTimeSinceLastAction::~CAttackManagerTimeSinceLastAction() {}

TYPEDEF_CLASS_SOURCE(AttackManagerTimeSinceLastAction, 0x0c04c05d)
TYPEDEF_CLASS_BUILDS(AttackManagerTimeSinceLastAction, AttackManagerScoringCriterion)

float CAttackManagerTimeSinceLastAction::CalculateScore(CStateManager& mgr,
                                                        const NCreatureAction::SActionTokenRequest& request) {
  CStateManagerObject& objects = mgr.ObjectManager();
  const CGameObjectComponent* component = objects.GetComponentById(request.mCreature);
  const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity != nullptr) {
    const TUniqueId id = entity->GetFirstComponentByComponentType(EGOComponentType(0x949e5bbe));
    if (id != kInvalidUniqueId) {
      if (const CGameObjectComponent* actions = objects.ComponentById(id)) {
        return static_cast< const CCreatureDeployActionBehaviorGOC* >(actions)->GetTimeSinceLastAction();
      }
    }
  }
  return 3.4028235e38f;
}
