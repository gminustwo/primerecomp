#pragma once

#include "Kyoto/CStringCRC32.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "types.h"

class CAnimationControllerProxy;
class CCollisionLogicGOC;
class CCreatureTargetingGOC;
class CDataEnumValue;
class CDynamicActorCollisionGOC;
class CEntityGOC;
class CPathFindSearch;
class CStateManager;
class CTransform4f;

// Who a condition is about, and what conditions can ask. The game has no table for it: surely all of it is pure.
class IConditionEvaluator {
public:
  inline virtual ~IConditionEvaluator() {}
  virtual const CEntityGOC& GetEntityGOC() const = 0;
  virtual const CTransform4f& GetTransform() const = 0;
  virtual CTransform4f GetAimingTransform(const CStateManager& mgr) const = 0;
  virtual const CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const = 0;
  virtual bool HasPathFindSearch() const = 0;
  virtual CPathFindSearch* GetPathFindSearch(const CStateManager& mgr) const = 0;
  virtual const CAnimationControllerProxy* GetAnimationControllerProxy(const CStateManager& mgr) const = 0;
  virtual const CCreatureTargetingGOC* GetTargeting(const CStateManager& mgr) const = 0;
  virtual const CCollisionLogicGOC* GetCollisionLogic(const CStateManager& mgr) const = 0;
  virtual float GetTimeSinceDamagedCurrentTarget(const CStateManager& mgr) const = 0;
  virtual float GetTimeSinceAnyDamageApplied(const CStateManager& mgr) const = 0;
  virtual float GetTimeWithLineOfSight(const CStateManager& mgr, TUniqueId target) const = 0;
  virtual CStringCRC32 GetActionTag(const CStateManager& mgr) const = 0;
  virtual bool IsActionTokenAvailable(const CStateManager& mgr, const CDataEnumValue& tokenType) const = 0;
};
