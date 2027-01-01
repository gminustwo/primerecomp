#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionHealthPhase.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CHealthPhasesGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionHealthPhase::CCreatureConditionHealthPhase(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionHealthPhase::~CCreatureConditionHealthPhase() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionHealthPhase, 0x1c4dfc86)
TYPEDEF_CLASS_BUILDS(CreatureConditionHealthPhase, CreatureCondition)

void CCreatureConditionHealthPhase::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionHealthPhase::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                           const CUseConditionTarget* target) const {
  const CEntityGOC* entity;
  if (GetData().mCreatureCondition_Participant == NCreatureCondition::kP_Self) {
    entity = &evaluator.GetEntityGOC();
  } else {
    entity = target ? target->GetEntityGOC() : nullptr;
    if (!entity) {
      return false;
    }
  }
  const CHealthPhasesGOC* phases = FindComponent< CHealthPhasesGOC >(mgr, *entity, 0xe7c5ba34);
  if (!phases) {
    const CCreatureHealthGOC* health = FindComponent< CCreatureHealthGOC >(mgr, *entity, 0x81519976);
    if (!health) {
      return false;
    }
    CStateManagerObject& objects = const_cast< CStateManager& >(mgr).ObjectManager();
    phases = CHealthPhasesGOC::CastToPtr(objects.ComponentById(health->FindLinkedComponent(
        objects, CCreatureHealthGOC::skSL_HealthPhases, EComponentInterfaceType(0xe7c5ba34))));
    if (!phases) {
      return false;
    }
  }
  return NCreatureCondition::Compare(GetData().mCreatureCondition_ComparisonType, phases->GetCurrentPhase(),
                                     GetData().mPhase);
}
