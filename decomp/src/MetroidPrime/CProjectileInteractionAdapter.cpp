#include "MetroidPrime/CProjectileInteractionAdapter.hpp"

#include "MetroidPrime/CContactResult.hpp"
#include "MetroidPrime/CCreatureRulesConditions.hpp"
#include "MetroidPrime/Components/CProjectileGOC.hpp"

CProjectileInteractionAdapter::CProjectileInteractionAdapter(CProjectileGOC& projectile) : mProjectile(projectile) {}

CContactResult CProjectileInteractionAdapter::ProcessContact(CStateManager&, const CContactResult& a,
                                                             const CContactResult&) {
  return a;
}

void CProjectileInteractionAdapter::UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity,
                                                     IRulesConditions& conditions) const {
  if (conditions.GetType() == 0) {
    BuildConditionsForCreature(mgr, entity, conditions);
  }
}

void CProjectileInteractionAdapter::BuildConditionsForCreature(const CStateManager&, const CEntityGOC&,
                                                               IRulesConditions& conditions) const {
  conditions.SetCondition('OPRJ', CRuleValue(true));
}

bool CProjectileInteractionAdapter::IsValidForCompositeBoundsCheck(const CStateManager&, const CAABox&) const {
  return false;
}

rstl::optional_object< CVector3f >
CProjectileInteractionAdapter::GetProjectileVelocityWR(const CStateManager&) const {
  return rstl::optional_object< CVector3f >(mProjectile.GetVelocity());
}

bool CProjectileInteractionAdapter::CanProcessContact() const { return true; }
