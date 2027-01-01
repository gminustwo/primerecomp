#include "MetroidPrime/NActorTargeting.hpp"

#include "Kyoto/CDataEnumBitField.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Collision/CCollidableObject.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAiTargetManagerGOC.hpp"
#include "MetroidPrime/Components/CCreatureDespawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureFallBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHitReactionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHurlBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CCreatureSpawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetableGOC.hpp"
#include "MetroidPrime/Components/CCreatureTargetingGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CPathFindGOC.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/NProjectile.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAiTargetManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreaturePositioning.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"

static const uint kCreatureContextInteractionType = 0x931b692f; // CCreatureContextInteractionGOC
static const uint kCoverPointType = 0xc0366dc7;                 // CCoverPointGOC
static const uint kScorableTargetType = 0x3254e042;             // CScorableTargetGOC
static const uint kTouchableInterface = 0x3f069be4;             // ITouchableGOC
static const uint kFallBehaviorType = 0x01b1ebdd;               // CCreatureFallBehaviorGOC
static const ushort kIsCreature = 0x100;                        // CEntityGOC's flag; the name is a guess

namespace NActorTargeting {

static inline bool HasRoom(const TPossibleTargets& targets) {
  return uint(targets.size()) < uint(targets.capacity());
}

static inline SPossibleTarget MakeTarget(TUniqueId id) {
  SPossibleTarget target;
  target.mId = id;
  target.mPriority = 0.f;
  return target;
}

static inline float DistanceSquared(const CVector3f& a, const CVector3f& b) {
  const CVector3f delta = a - b;
  return CVector3f::Dot(delta, delta);
}

// Half of the longer side.
static inline float RadiusOf(const CAABox& box) {
  const float radius = CMath::FastMax(box.GetMaxPoint().GetX() - box.GetMinPoint().GetX(),
                                      box.GetMaxPoint().GetZ() - box.GetMinPoint().GetZ()) *
                       0.5f;
  return __builtin_fabsf(radius) < 1e-5f ? 0.5f : radius;
}

static inline CVector3f DirectionOrZero(const CVector3f& delta) {
  return delta.IsNormalizable() ? delta : CVector3f::skZeroVector;
}

CAiTargetManagerGOC* AiTargetManagerGOC(CStateManager& mgr) {
  return CAiTargetManagerGOC::CastToPtr(
      mgr.ObjectManager().ComponentById(mgr.GameData()->GetAiTargetManagerId()));
}

const CAiTargetManagerGOC* GetAiTargetManagerGOC(const CStateManager& mgr) {
  return CAiTargetManagerGOC::CastToConstPtr(
      mgr.GetObjectManager().GetComponentById(mgr.GameData()->GetAiTargetManagerId()));
}

const CDataEnumValue& TargetType_Player(const CStateManager& mgr) {
  if (const CAiTargetManagerGOC* manager = GetAiTargetManagerGOC(mgr)) {
    return manager->GetManagerProperties().mPlayerType;
  }
  return CDataEnumValue::Invalid();
}

const CDataEnumBitField& TargetType_AI(const CStateManager& mgr) {
  if (const CAiTargetManagerGOC* manager = GetAiTargetManagerGOC(mgr)) {
    return manager->GetManagerProperties().mAiTypes;
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

const CDataEnumBitField& TargetType_Projectile(const CStateManager& mgr) {
  if (const CAiTargetManagerGOC* manager = GetAiTargetManagerGOC(mgr)) {
    return manager->GetManagerProperties().mProjectileTypes;
  }
  static const CDataEnumBitField skNone;
  return skNone;
}

bool IsTargetTypeAi(const CStateManager& mgr, const CDataEnumValue& type) {
  bool isAi = false;
  if (const CAiTargetManagerGOC* manager = GetAiTargetManagerGOC(mgr)) {
    manager->GetManagerProperties().mAiTypes.TryLookupBitValue(type, isAi);
    return isAi;
  }
  return false;
}

float GetEntityRadius(const CStateManager& mgr, const CEntityGOC& entity) {
  if (const CCreaturePositioningGOC* positioning =
          FindComponent< CCreaturePositioningGOC >(mgr, entity, kGOC_CreaturePositioning)) {
    return positioning->GetProperties().mCollisionRadius;
  }
  if (const CScorableTargetGOC* target = FindComponent< CScorableTargetGOC >(mgr, entity, kScorableTargetType)) {
    return target->GetPhysicalRadius(mgr);
  }
  const TUniqueId touchable =
      entity.GetFirstComponentByInterfaceType(mgr.GetObjectManager(), EComponentInterfaceType(kTouchableInterface));
  if (touchable != kInvalidUniqueId) {
    if (const CGameObjectComponent* component =
            const_cast< CStateManager& >(mgr).ObjectManager().ComponentById(touchable)) {
      return RadiusOf(static_cast< const ITouchableGOC* >(component)->GetTouchBounds(mgr));
    }
  }
  if (const CPhysicsObject* physics = NEntityUtils::GetPhysicsObject(mgr, entity)) {
    const rstl::ncrc_ptr< CCollidableObject > object = physics->GetState().GetCollisionObject();
    if (object.get() != nullptr) {
      return RadiusOf(object->GetAABox());
    }
  }
  if (entity.GetFirstComponentByComponentType(EGOComponentType(kCreatureContextInteractionType)) !=
          kInvalidUniqueId ||
      entity.GetFirstComponentByComponentType(EGOComponentType(kCoverPointType)) != kInvalidUniqueId) {
    return 0.f;
  }
  return 0.5f;
}

bool HasPhysicalRadius(const CEntityGOC& entity) {
  return entity.GetFirstComponentByComponentType(EGOComponentType(kGOC_CreaturePositioning)) != kInvalidUniqueId ||
         entity.GetFirstComponentByComponentType(EGOComponentType(kScorableTargetType)) != kInvalidUniqueId;
}

bool IsAlive(const CStateManager& mgr, const CEntityGOC& entity) {
  if (!entity.IsReallyActive()) {
    return false;
  }
  const CTakeDamageGOC* const damage =
      CTakeDamageGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(entity.GetFirstComponentByInterfaceType(
          mgr.GetObjectManager(), EComponentInterfaceType(kGOC_TakeDamage))));
  if (damage != nullptr && damage->GetMaxHP(mgr) > 0) {
    return damage->IsAlive(mgr);
  }
  return true;
}

bool IsFalling(const CStateManager& mgr, const CEntityGOC& entity) {
  if (!entity.IsReallyActive() || !entity.HasAnyFlag(kIsCreature)) {
    return false;
  }
  const CDynamicActorCollisionGOC* const collision =
      FindComponent< CDynamicActorCollisionGOC >(mgr, entity, kGOC_DynamicActorCollision);
  if (collision != nullptr && collision->GetFramesInAir() == 0) {
    return false;
  }
  const CCreatureMovementGOC* const movement =
      FindComponent< CCreatureMovementGOC >(mgr, entity, kGOC_CreatureMovement);
  if (movement != nullptr && !movement->IsGravityEnabled(mgr)) {
    return false;
  }
  const CCreatureFallBehaviorGOC* const fall =
      FindComponent< CCreatureFallBehaviorGOC >(mgr, entity, kFallBehaviorType);
  return fall != nullptr && !fall->IsJumping(mgr);
}

bool IsInHurlReaction(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureHurlBehaviorGOC* const hurl =
      FindComponent< CCreatureHurlBehaviorGOC >(mgr, entity, kGOC_CreatureHurlBehavior);
  return hurl != nullptr && hurl->IsHurling();
}

bool IsInKnockbackReaction(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureHitReactionBehaviorGOC* const reaction =
      FindComponent< CCreatureHitReactionBehaviorGOC >(mgr, entity, kGOC_CreatureHitReactionBehavior);
  return reaction != nullptr && reaction->IsInKnockback();
}

bool IsSpawning(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureSpawnBehaviorGOC* const spawn =
      FindComponent< CCreatureSpawnBehaviorGOC >(mgr, entity, kGOC_CreatureSpawnBehavior);
  return spawn != nullptr && spawn->IsInSpawn();
}

bool IsDespawningCreature(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureDespawnBehaviorGOC* const despawn =
      FindComponent< CCreatureDespawnBehaviorGOC >(mgr, entity, kGOC_CreatureDespawnBehavior);
  return despawn != nullptr && despawn->IsInDespawn();
}

bool IsEvading(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureEvadeBehaviorGOC* const evade =
      FindComponent< CCreatureEvadeBehaviorGOC >(mgr, entity, kGOC_CreatureEvadeBehavior);
  return evade != nullptr && evade->IsInEvade();
}

bool ShouldNotAttack(const CStateManager& mgr, const CEntityGOC& entity) {
  if (mgr.GetCurrentTimeScale() < 1.f) {
    return true;
  }
  return IsDespawningCreature(mgr, entity);
}

TAreaId GetCurrentAreaIdForEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  if (entity.IsPlayer()) {
    return mgr.AreaManager()->GetCurrentAreaId();
  }
  if (const CPathFindGOC* path = FindComponent< CPathFindGOC >(mgr, entity, kGOC_PathFind)) {
    if (const CPFArea* area = path->GetSearch()->GetArea()) {
      const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(area->GetComponentId());
      if (component != nullptr && component->GetEntityGOC() != nullptr) {
        return component->GetEntityGOC()->GetAreaId();
      }
    }
  }
  return entity.GetAreaId();
}

bool IsPlayerMoving(const CStateManager& mgr) {
  if (const CEntityGOC* player = mgr.GameData()->GetPlayer()) {
    return !close_enough(NPlayerUtils::GetPlayerVelocity(*player, mgr), CVector3f::skZeroVector, 0.0001f);
  }
  return false;
}

bool CreatureIsTargetable(const CStateManager& mgr, const CEntityGOC& entity) {
  if (!entity.HasAnyFlag(kIsCreature)) {
    return true;
  }
  const CCreatureTargetableGOC* const targetable =
      FindComponent< CCreatureTargetableGOC >(mgr, entity, kGOC_CreatureTargetable);
  return targetable != nullptr && targetable->IsReallyActive() && targetable->IsTargetable();
}

TUniqueId GetTargetOfEntity(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, entity, kGOC_CreatureTargeting);
  return targeting != nullptr ? targeting->GetTargetId() : kInvalidUniqueId;
}

TUniqueId GetMostRecentTargetOfEntity(const CStateManager& mgr, const CEntityGOC& entity, float time) {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, entity, kGOC_CreatureTargeting);
  return targeting != nullptr ? targeting->GetMostRecentTargetEntityGOCId(time) : kInvalidUniqueId;
}

const CEntityGOC* GetTargetEntityGoc(const CStateManager& mgr, const CEntityGOC& entity) {
  const CCreatureTargetingGOC* const targeting =
      FindComponent< CCreatureTargetingGOC >(mgr, entity, kGOC_CreatureTargeting);
  return targeting != nullptr ? targeting->GetTargetEntityGOC(mgr) : nullptr;
}

const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& entity, float dt) {
  if (const CEntityGOC* target = GetTargetEntityGoc(mgr, entity)) {
    return GetDesiredFaceTargetDir(mgr, *target, entity, dt);
  }
  return CVector3f(0.f, 0.f, 0.f);
}

const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& target,
                                        const CEntityGOC& entity, float dt) {
  return GetDesiredFaceTargetDir(mgr, target, entity.Placement().mTranslation, dt);
}

const CVector3f GetDesiredFaceTargetDir(const CVector3f& to, const CVector3f& from) {
  return DirectionOrZero(to - from);
}

const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CEntityGOC& target, const CVector3f& from,
                                        float dt) {
  return GetDesiredFaceTargetDir(NProjectile::PredictTargetPosition(mgr, target, dt), from);
}

const CVector3f GetDesiredFaceTargetDir(const CStateManager& mgr, const CCreatureTargetingGOC& targeting,
                                        float dt) {
  if (const CEntityGOC* target = targeting.GetTargetEntityGOC(mgr)) {
    return GetDesiredFaceTargetDir(mgr, *target, *targeting.GetEntityGOC(), dt);
  }
  return CVector3f(0.f, 0.f, 0.f);
}

bool IsPlayerJumping(const CStateManager& mgr, const CEntityGOC& entity) { return false; }

bool IsTargetDistanceWithin(const CStateManager& mgr, const CCreatureTargetingGOC& targeting, float distance) {
  const CEntityGOC* const target = targeting.GetTargetEntityGOC(mgr);
  return target != nullptr && DistanceSquared(targeting.GetEntityGOC()->Placement().mTranslation,
                                              target->Placement().mTranslation) <= distance * distance;
}

void AddPlayerAsPossibleTarget(const CStateManager& mgr, TPossibleTargets& targets) {
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player != nullptr && HasRoom(targets)) {
    targets.insert_unique_sorted(player->GetUniqueId(), MakeTarget(player->GetUniqueId()));
  }
}

void AddAIAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets, const CVector3f& position,
                            TUniqueId self, float distance) {
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    if (creature->GetEntityUniqueId() == self || !creature->IsReallyActive()) {
      continue;
    }
    const CEntityGOC& entity = *creature->GetEntityGOC();
    if (DistanceSquared(entity.Placement().mTranslation, position) > distance ||
        IsDespawningCreature(mgr, entity)) {
      continue;
    }
    if (!HasRoom(targets)) {
      return;
    }
    targets.insert_unique_sorted(creature->GetEntityUniqueId(), MakeTarget(creature->GetEntityUniqueId()));
  }
}

void AddProjectilesAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets, const CVector3f& position,
                                     TUniqueId self, float distance) {
  TGameObjectIterator< TProjectileList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Projectiles));
  while (const IProjectileGOC* const projectile = it.Next()) {
    if (!projectile->IsReallyActive() || projectile->GetOriginatorEntityId() == self ||
        DistanceSquared(projectile->GetEntityGOC()->Placement().mTranslation, position) > distance) {
      continue;
    }
    if (!HasRoom(targets)) {
      return;
    }
    targets.insert_unique_sorted(projectile->GetEntityUniqueId(), MakeTarget(projectile->GetEntityUniqueId()));
  }
}

void AddLinkedTargetsAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets,
                                       const rstl::vector< TUniqueId >& linked) {
  for (const TUniqueId& id : linked) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
    const CEntityGOC* const entity = component != nullptr ? component->GetEntityGOC() : nullptr;
    if (entity == nullptr || !entity->IsReallyActive()) {
      continue;
    }
    if (!HasRoom(targets)) {
      return;
    }
    targets.insert_unique_sorted(entity->GetUniqueId(), MakeTarget(entity->GetUniqueId()));
  }
}

void AddAiTargetTypesAsPossibleTargets(const CStateManager& mgr, TPossibleTargets& targets,
                                       const CDataEnumBitField& types, const CVector3f& position, float distance) {
  for (const auto& list : mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_AiTargets)) {
    if (list.get() == nullptr) {
      continue;
    }
    const TAiTargetList::TObjects& objects = static_cast< const TAiTargetList& >(*list).GetObjects();
    for (const CAiTargetGOC* target = objects.first(); target != nullptr;
         target = TAiTargetList::TObjects::next(*target)) {
      if (!target->IsReallyActive() || !target->GetTargetTypes().AnyMatchingSetBits(types) ||
          DistanceSquared(target->GetEntityGOC()->Placement().mTranslation, position) > distance) {
        continue;
      }
      if (!HasRoom(targets)) {
        return;
      }
      targets.insert_unique_sorted(target->GetEntityGOC()->GetUniqueId(),
                                   MakeTarget(target->GetEntityGOC()->GetUniqueId()));
    }
  }
}

} // namespace NActorTargeting
