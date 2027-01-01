#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// A creature as its conditions see it; they can be asked as if it were somewhere else.
class CCreatureAccess : public IConditionEvaluator {
public:
  inline explicit CCreatureAccess(const CEntityGOC& entity) : mEntity(&entity) {}
  inline CCreatureAccess(const CEntityGOC& entity, const rstl::optional_object< CTransform4f >& transform)
  : mEntity(&entity), mTransform(transform) {}
  ~CCreatureAccess() override;
  const CEntityGOC& GetEntityGOC() const override;
  const CTransform4f& GetTransform() const override;
  CTransform4f GetAimingTransform(const CStateManager& mgr) const override;
  const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const override;
  bool HasPathFindSearch() const override;
  CPathFindSearch* GetPathFindSearch(const CStateManager& mgr) const override;
  const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const override;
  const CCreatureTargetingGOC* GetTargeting(const CStateManager& mgr) const override;
  const CCollisionLogicGOC* GetCollisionLogic(const CStateManager& mgr) const override;
  float GetTimeSinceDamagedCurrentTarget(const CStateManager& mgr) const override;
  float GetTimeSinceAnyDamageApplied(const CStateManager& mgr) const override;
  float GetTimeWithLineOfSight(const CStateManager& mgr, TUniqueId target) const override;
  CStringCRC32 GetActionTag(const CStateManager& mgr) const override;
  bool IsActionTokenAvailable(const CStateManager& mgr, const CDataEnumValue& tokenType) const override;

private:
  const CEntityGOC* mEntity;
  rstl::optional_object< CTransform4f > mTransform;
};
CHECK_SIZEOF(CCreatureAccess, 0x48);
