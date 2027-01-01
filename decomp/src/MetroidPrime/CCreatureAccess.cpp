#include "MetroidPrime/CCreatureAccess.hpp"

#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/CCreatureAimingGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CLineOfSightGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"

CCreatureAccess::~CCreatureAccess() {}

const CEntityGOC& CCreatureAccess::GetEntityGOC() const { return *mEntity; }

const CTransform4f& CCreatureAccess::GetTransform() const {
  return mTransform.valid() ? *mTransform : mEntity->EntityGOC()->Placement().mTransform;
}

CTransform4f CCreatureAccess::GetAimingTransform(const CStateManager& mgr) const {
  CTransform4f transform = GetTransform();
  if (const CCreatureAimingGOC* aiming = FindComponent< CCreatureAimingGOC >(mgr, *mEntity, 0x87cf06df)) {
    transform = aiming->GetCurrentAimTransformWR(mgr);
  }
  return transform;
}

const CDynamicActorCollisionGOC* CCreatureAccess::GetPhysicsComponent(const CStateManager& mgr) const {
  return FindComponent< CDynamicActorCollisionGOC >(mgr, *mEntity, 0x21c57d2b);
}

bool CCreatureAccess::HasPathFindSearch() const {
  return mEntity->GetFirstComponentByComponentType(EGOComponentType(0xd0368513)) != kInvalidUniqueId; // CPathFindGOC
}

CPathFindSearch* CCreatureAccess::GetPathFindSearch(const CStateManager& mgr) const {
  const CPathFindGOC* pathFind = FindComponent< CPathFindGOC >(mgr, *mEntity, 0xd0368513);
  return pathFind ? pathFind->GetSearch() : nullptr;
}

const CAnimationControllerProxy* CCreatureAccess::GetAnimationControllerProxy(const CStateManager& mgr) const {
  const TUniqueId id = mEntity->GetFirstComponentByComponentType(EGOComponentType(0xbca078f7));
  return static_cast< const CAnimationControllerGOC* >(
             const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id))
      ->GetProxy();
}

const CCreatureTargetingGOC* CCreatureAccess::GetTargeting(const CStateManager& mgr) const {
  return FindComponent< CCreatureTargetingGOC >(mgr, *mEntity, 0x2095a979);
}

const CCollisionLogicGOC* CCreatureAccess::GetCollisionLogic(const CStateManager& mgr) const {
  return FindComponent< CCollisionLogicGOC >(mgr, *mEntity, 0x4368e960);
}

float CCreatureAccess::GetTimeSinceDamagedCurrentTarget(const CStateManager& mgr) const {
  if (const CCreatureDeployActionBehaviorGOC* actions =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, *mEntity, 0x949e5bbe)) {
    return actions->GetTimeSinceDamagedCurrentTarget();
  }
  return 0.f;
}

float CCreatureAccess::GetTimeSinceAnyDamageApplied(const CStateManager& mgr) const {
  if (const CCreatureDeployActionBehaviorGOC* actions =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, *mEntity, 0x949e5bbe)) {
    return actions->GetTimeSinceAnyDamageApplied();
  }
  return 0.f;
}

float CCreatureAccess::GetTimeWithLineOfSight(const CStateManager& mgr, TUniqueId target) const {
  if (const CLineOfSightGOC* lineOfSight = FindComponent< CLineOfSightGOC >(mgr, *mEntity, 0xb1a9eced)) {
    return lineOfSight->GetTimeWithLineOfSight(target);
  }
  return 0.f;
}

CStringCRC32 CCreatureAccess::GetActionTag(const CStateManager& mgr) const {
  if (const CCreatureDeployActionBehaviorGOC* actions =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, *mEntity, 0x949e5bbe)) {
    return actions->GetActionTag();
  }
  return CStringCRC32();
}

bool CCreatureAccess::IsActionTokenAvailable(const CStateManager& mgr, const CDataEnumValue& tokenType) const {
  if (const CCreatureDeployActionBehaviorGOC* actions =
          FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, *mEntity, 0x949e5bbe)) {
    return actions->IsActionTokenAvailable(mgr, tokenType);
  }
  return false;
}
