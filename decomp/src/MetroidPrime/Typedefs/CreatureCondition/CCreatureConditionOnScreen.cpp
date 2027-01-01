#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionOnScreen.hpp"

#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

CCreatureConditionOnScreen::CCreatureConditionOnScreen(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties) {}

CCreatureConditionOnScreen::~CCreatureConditionOnScreen() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionOnScreen, 0xc9bdf35c)
TYPEDEF_CLASS_BUILDS(CreatureConditionOnScreen, CreatureCondition)

void CCreatureConditionOnScreen::Initialize(CStateManager& mgr, CEntityGOC& entity) {}

bool CCreatureConditionOnScreen::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                        const CUseConditionTarget* target) const {
  const CEntityGOC* entity =
      NCreatureCondition::GetParticipant(GetData().mCreatureCondition_Participant, evaluator, target);
  if (!entity) {
    return false;
  }
  return GetData().mMustBeVisible ? NEntityUtils::IsOnScreenAndVisible(mgr, *entity)
                                  : NEntityUtils::IsOnScreen(mgr, *entity);
}
