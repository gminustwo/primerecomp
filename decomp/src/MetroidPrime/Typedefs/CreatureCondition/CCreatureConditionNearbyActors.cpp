#include "MetroidPrime/Typedefs/CreatureCondition/CCreatureConditionNearbyActors.hpp"

#include "MetroidPrime/CCreatureAccess.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CUseConditionTarget.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IConditionEvaluator.hpp"
#include "MetroidPrime/Typedefs/CreatureCondition/NCreatureCondition.hpp"

// The bits of an entity that tell what it is.
enum { kNE_Player = 0x80, kNE_Creatures = 0x100, kNE_Projectiles = 0x800 };

bool CCreatureConditionNearbyActors::ShouldIncludeActor(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                                        const CEntityGOC& entity) const {
  if (entity.GetUniqueId() == evaluator.GetEntityGOC().GetUniqueId() || !entity.HasAnyFlag(mTypes)) {
    return false;
  }
  const CUseConditionTarget target(entity);
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get() && !mConditions[i]->Passes(mgr, evaluator, &target)) {
      return false;
    }
  }
  return true;
}

CCreatureConditionNearbyActors::CCreatureConditionNearbyActors(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreatureCondition(properties), mTypes(0) {
  if (GetData().mNearbyEntityFlags.mCreatures) {
    mTypes |= kNE_Creatures;
  }
  if (GetData().mNearbyEntityFlags.mPlayer) {
    mTypes |= kNE_Player;
  }
  if (GetData().mNearbyEntityFlags.mProjectiles) {
    mTypes |= kNE_Projectiles;
  }
  mConditions.reserve(GetData().mConditions.size());
  for (const rstl::rc_ptr< SLdrICreatureCondition >& condition : GetData().mConditions) {
    mConditions.push_back(ICreatureCondition::BuildFromScriptData(condition));
  }
}

CCreatureConditionNearbyActors::~CCreatureConditionNearbyActors() {}

TYPEDEF_CLASS_SOURCE(CreatureConditionNearbyActors, 0xe763a808)
TYPEDEF_CLASS_BUILDS(CreatureConditionNearbyActors, CreatureCondition)

void CCreatureConditionNearbyActors::Initialize(CStateManager& mgr, CEntityGOC& entity) {
  for (int i = 0; i < mConditions.size(); ++i) {
    if (mConditions[i].get()) {
      mConditions[i]->Initialize(mgr, entity);
    }
  }
}

bool CCreatureConditionNearbyActors::Passes(const CStateManager& mgr, const IConditionEvaluator& evaluator,
                                            const CUseConditionTarget* target) const {
  if (mConditions.empty() || mTypes == 0) {
    return false;
  }
  const CEntityGOC* entity =
      NCreatureCondition::GetParticipant(GetData().mCreatureCondition_Participant, evaluator, target);
  if (!entity) {
    return false;
  }
  int count = 0;
  const CCreatureAccess access(*entity);
  if ((mTypes & kNE_Creatures) != 0) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
      if (!list) {
        continue;
      }
      for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
           creature != nullptr; creature = creature->GetNextCreature()) {
        if (ShouldIncludeActor(mgr, access, *creature->EntityGOC()) && ++count >= GetData().mMinCount) {
          return true;
        }
      }
    }
  }
  if ((mTypes & kNE_Player) != 0) {
    const CEntityGOC* player = mgr.GameData()->GetPlayer();
    if (player && ShouldIncludeActor(mgr, access, *player) && ++count >= GetData().mMinCount) {
      return true;
    }
  }
  if ((mTypes & kNE_Projectiles) != 0) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Projectiles)) {
      if (!list) {
        continue;
      }
      for (const IProjectileGOC* projectile = static_cast< const TProjectileList& >(*list).GetObjects().first();
           projectile != nullptr; projectile = projectile->mLinkProjectile.mNext) {
        if (!projectile->IsWaitingForEndOfFlightEffect() &&
            ShouldIncludeActor(mgr, access, *projectile->EntityGOC()) && ++count >= GetData().mMinCount) {
          return true;
        }
      }
    }
  }
  return count >= GetData().mMinCount;
}
