#pragma once

#include "MetroidPrime/IActorInteractionAdapter.hpp"

class CCollisionLogicGOC;
class CCreatureHealthGOC;
class CCreatureRulesGOC;
class CDynamicActorCollisionGOC;

// Answers for a creature when it touches another actor.
class CCreatureInteractionAdapter : public IActorInteractionAdapter {
public:
  CCreatureInteractionAdapter(const CEntityGOC& entity, const CDynamicActorCollisionGOC& collision,
                              const CCollisionLogicGOC& logic, const CCreatureRulesGOC& rules, CCreatureHealthGOC& health);

  CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b) override;
  void UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity, IRulesConditions& conditions) const override;
  rstl::optional_object< CVector3f > GetProjectileVelocityWR(const CStateManager& mgr) const override;
  bool IsValidForCompositeBoundsCheck(const CStateManager& mgr, const CAABox& bounds) const override;
  void StartColorFlash(CStateManager& mgr, const CColor4f& color) override;

  void BuildConditionsForCreature(const CStateManager& mgr, const CEntityGOC& entity, IRulesConditions& conditions) const;

private:
  const CEntityGOC& mEntity;
  const CDynamicActorCollisionGOC& mCollision;
  const CCollisionLogicGOC& mLogic;
  const CCreatureRulesGOC& mRules;
  CCreatureHealthGOC& mHealth;
};
CHECK_SIZEOF(CCreatureInteractionAdapter, 0x30);
