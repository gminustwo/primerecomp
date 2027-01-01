#include "MetroidPrime/NActorUtils.hpp"

#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CCinematicCamera.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOrientationAxisFlags.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"

namespace NActorUtils {
static const EGOComponentType skCreatureTargetingType = EGOComponentType(0x2095a979); // the name is a guess

bool CValidAIPredicate::IsValid(const CStateManager& mgr, TUniqueId id) const { return true; }

CEnemyTargetingPlayerPredicate::CEnemyTargetingPlayerPredicate() {}

bool CEnemyTargetingPlayerPredicate::IsValid(const CStateManager& mgr, TUniqueId id) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  if (entity == nullptr ||
      !NFaction::AllEnemyAI(mgr).AnyMatchingSetBits(NFaction::GetFactions(objects, *entity)) ||
      !NActorTargeting::IsAlive(mgr, *entity)) {
    return false;
  }
  const TUniqueId targetingId = entity->GetFirstComponentByComponentType(skCreatureTargetingType);
  if (targetingId == kInvalidUniqueId) {
    return false;
  }
  const CCreatureTargetingGOC* const targeting = static_cast< const CCreatureTargetingGOC* >(
      const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(targetingId));
  return targeting != nullptr && targeting->TargetIsPlayer(mgr);
}

CEnemyNearbyPredicate::CEnemyNearbyPredicate(const CVector3f& position, float distance,
                                             const CDataEnumBitField& factions)
: mPosition(position), mDistanceSquared(distance * distance), mFactions(factions) {}

bool CEnemyNearbyPredicate::IsValid(const CStateManager& mgr, TUniqueId id) const {
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const CGameObjectComponent* const component = objects.GetComponentById(id);
  const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
  return entity != nullptr && (entity->Placement().mTranslation - mPosition).MagSquared() <= mDistanceSquared &&
         mFactions.AnyMatchingSetBits(NFaction::GetFactions(objects, *entity));
}

bool is_ai_actor(const CEntityGOC& entity) { return entity.HasAnyFlag(0x100); }

bool should_freeze_for_cinematic(const CEntityGOC& entity, const CStateManager& mgr) {
  const CCameraManager* const cameras = mgr.DisplayManager()->GetCameraManager();
  return cameras->IsInCinematicCamera() && !cameras->GetCinematicCamera()->GetFactions().AnyMatchingSetBits(
                                               NFaction::GetFactions(mgr.GetObjectManager(), entity));
}

int count_num_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CEntityGOC* exclude) {
  return count_num_active_ai_in_area(
      mgr, area, CExcludeEntityPredicate(exclude != nullptr ? exclude->GetUniqueId() : kInvalidUniqueId));
}

static inline bool IsActiveAIInArea(const CGameObjectComponent& component, TAreaId area) {
  return component.IsReallyActive() && component.EntityGOC()->GetAreaId() == area &&
         is_ai_actor(*component.EntityGOC());
}

int count_num_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate) {
  int count = 0;
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    if (IsActiveAIInArea(*creature, area) && predicate.IsValid(mgr, creature->GetEntityUniqueId())) {
      ++count;
    }
  }
  return count;
}

void find_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate,
                            rstl::growable_reserved_vector< TUniqueId, 32 >& out) {
  out.clear();
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    if (IsActiveAIInArea(*creature, area) && predicate.IsValid(mgr, creature->GetEntityUniqueId())) {
      out.reserve_by_double_for_push_back_if_overflowed();
      out.push_back(creature->GetUniqueId());
    }
  }
}

bool any_active_ai_in_area(const CStateManager& mgr, TAreaId area, const CValidAIPredicate& predicate) {
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    if (IsActiveAIInArea(*creature, area) && predicate.IsValid(mgr, creature->GetEntityUniqueId())) {
      return true;
    }
  }
  return false;
}

bool CExcludeEntityPredicate::IsValid(const CStateManager& mgr, TUniqueId id) const { return mId != id; }

EOrientationAxisFlags build_orientation_axis_flags(const SLdrOrientationAxisFlags& flags) {
  uint result = flags.mX;
  if (flags.mY) {
    result |= kOAF_Y;
  }
  if (flags.mZ) {
    result |= kOAF_Z;
  }
  return EOrientationAxisFlags(result);
}
} // namespace NActorUtils
