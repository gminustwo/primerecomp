#include "MetroidPrime/CCreatureInteractionAdapter.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"

CCreatureInteractionAdapter::CCreatureInteractionAdapter(const CEntityGOC& entity,
                                                         const CDynamicActorCollisionGOC& collision,
                                                         const CCollisionLogicGOC& logic, const CCreatureRulesGOC& rules,
                                                         CCreatureHealthGOC& health)
: mEntity(entity), mCollision(collision), mLogic(logic), mRules(rules), mHealth(health) {}

CContactResult CCreatureInteractionAdapter::ProcessContact(CStateManager& mgr, const CContactResult& a,
                                                           const CContactResult& b) {
  return a;
}

void CCreatureInteractionAdapter::UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity,
                                                   IRulesConditions& conditions) const {
  if (conditions.GetType() == 0) {
    BuildConditionsForCreature(mgr, entity, conditions);
  }
}

void CCreatureInteractionAdapter::BuildConditionsForCreature(const CStateManager& mgr, const CEntityGOC& entity,
                                                             IRulesConditions& conditions) const {
  conditions.SetCondition('OCPC', CRuleValue(true));
  conditions.SetCondition('OATK', CRuleValue(mRules.IsAttacking(mgr)));
  mRules.UpdateConditions(mgr, mEntity, static_cast< CCreatureRulesConditions& >(conditions),
                          CCreatureRulesGOC::kCT_Other);
}

bool CCreatureInteractionAdapter::IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const {
  return false;
}

rstl::optional_object< CVector3f >
CCreatureInteractionAdapter::GetProjectileVelocityWR(const CStateManager& mgr) const {
  return rstl::optional_object< CVector3f >();
}

void CCreatureInteractionAdapter::StartColorFlash(CStateManager& mgr, const CColor4f& color) {
  mHealth.StartColorAdditive(mgr, color, 0.33f);
}
