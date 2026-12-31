#include "MetroidPrime/Typedefs/TargetPriorityCriterion/CTargetPriorityCriterionTeamSize.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureObstruction.hpp"
#include "MetroidPrime/NFaction.hpp"

static const CGameObjectComponent* FindComponent(const CStateManager& mgr, const CEntityGOC& entity, int type) {
  const TUniqueId id = entity.GetFirstComponentByComponentType(EGOComponentType(type));
  return id != kInvalidUniqueId ? const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(id) : nullptr;
}

// How wide the way has to be, or less than nothing when that isn't known.
static float GetRadius(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const CGameObjectComponent* positioning = FindComponent(mgr, entity, 0xd5dcb013)) {
    return static_cast< const CCreaturePositioningGOC* >(positioning)->GetProperties().mCollisionRadius;
  }
  if (const CGameObjectComponent* creature = FindComponent(mgr, entity, 0x986ad9ea)) {
    return static_cast< const CCreatureBaseGOC* >(creature)->GetCollisionRadius();
  }
  return -1.f;
}

CTargetPriorityCriterionTeamSize::CTargetPriorityCriterionTeamSize(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ITargetPriorityCriterion(properties) {
  mWeight = 1.f;
}

CTargetPriorityCriterionTeamSize::~CTargetPriorityCriterionTeamSize() {}

TYPEDEF_CLASS_SOURCE(TargetPriorityCriterionTeamSize, 0xeb76a74e)
TYPEDEF_CLASS_BUILDS(TargetPriorityCriterionTeamSize, TargetPriorityCriterion)

void CTargetPriorityCriterionTeamSize::AdjustTargetPriority(const CStateManager& mgr,
                                                            const CCreatureTargetingGOC& targeting,
                                                            const CEntityGOC& entity,
                                                            NActorTargeting::SPossibleTarget& target) const {
  const SLdrTeamSizeTargetPriorityModifiers& modifiers = GetPriorityModifierScriptDataForTarget(mgr, target.mId);
  target.mPriority += mWeight * modifiers.mPriorityModifier;
  if (!modifiers.mPreferUntargeted && !modifiers.mBalanceTargeters) {
    return;
  }
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target.mId);
  const CEntityGOC* candidate = component != nullptr ? component->EntityGOC() : nullptr;
  if (candidate == nullptr) {
    return;
  }

  const CEntityGOC* current = targeting.GetTargetEntityGOC(mgr);
  const int currentCount = current != nullptr ? CalculateTargeterCountForTarget(mgr, *current) : 0;
  const int count = CalculateTargeterCountForTarget(mgr, *candidate);
  float bonus = 0.f;
  if (modifiers.mPreferUntargeted &&
      ((currentCount >= 2 && count == 0) || (count == 1 && targeting.GetTargetId() == target.mId))) {
    bonus = CMath::FastMax(modifiers.mUntargetedModifier, 0.f);
  }
  if (modifiers.mBalanceTargeters && currentCount - count >= modifiers.mMinTargeterDifference &&
      count <= modifiers.mMaxTargeters) {
    bonus = CMath::FastMax(modifiers.mBalanceModifier, bonus);
  }
  if (bonus == 0.f) {
    return;
  }
  const float radius = GetRadius(mgr, entity);
  if (radius >= 0.f) {
    NCreatureObstruction::SObstructedPathQueryOptions options(entity.Placement().mTranslation,
                                                              candidate->Placement().mTranslation, radius);
    options.mFactions = NFaction::AllFactions(mgr);
    options.mIgnored.push_back(entity.GetUniqueId());
    options.mIgnored.push_back(target.mId);
    if (NCreatureObstruction::IsPathObstructed(mgr, options)) {
      return;
    }
  }
  target.mPriority += bonus * mWeight;
}

const SLdrTeamSizeTargetPriorityModifiers&
CTargetPriorityCriterionTeamSize::GetPriorityModifierScriptDataForTarget(const CStateManager& mgr,
                                                                         const TUniqueId& target) const {
  const CGameObjectComponent* component = mgr.GetObjectManager().GetComponentById(target);
  if (const CEntityGOC* entity = component != nullptr ? component->EntityGOC() : nullptr) {
    if (entity->IsPlayer()) {
      return GetData().mPlayerModifiers;
    }
    if (const CGameObjectComponent* found = FindComponent(mgr, *entity, 0x9e20d0af)) {
      return static_cast< const CAiTargetGOC* >(found)->GetProperties().mTeamSizeTargetPriorityModifiers;
    }
  }
  return GetData().mAiModifiers;
}

int CTargetPriorityCriterionTeamSize::CalculateTargeterCountForTarget(const CStateManager& mgr,
                                                                      const CEntityGOC& target) const {
  const TUniqueId targetId = target.GetEntityUniqueId();
  int count = 0;
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
    if (!list) {
      continue;
    }
    for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
         creature != nullptr; creature = creature->GetNextCreature()) {
      const CGameObjectComponent* found = FindComponent(mgr, *creature->EntityGOC(), 0x2095a979);
      if (found != nullptr && static_cast< const CCreatureTargetingGOC* >(found)->GetTargetId() == targetId) {
        ++count;
      }
    }
  }
  return count;
}
