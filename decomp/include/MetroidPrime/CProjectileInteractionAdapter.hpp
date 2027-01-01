#pragma once

#include "MetroidPrime/IActorInteractionAdapter.hpp"

class CProjectileGOC;

// Answers for a projectile when it touches another actor.
class CProjectileInteractionAdapter final : public IActorInteractionAdapter {
public:
  CProjectileInteractionAdapter(CProjectileGOC& projectile);
  CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b) override;
  void UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity, IRulesConditions& conditions) const override;
  rstl::optional_object< CVector3f > GetProjectileVelocityWR(const CStateManager& mgr) const override;
  bool IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const override;

  bool CanProcessContact() const;
  void BuildConditionsForCreature(const CStateManager& mgr, const CEntityGOC& entity, IRulesConditions& conditions) const;

private:
  CProjectileGOC& mProjectile;
};
CHECK_SIZEOF(CProjectileInteractionAdapter, 0x10);
