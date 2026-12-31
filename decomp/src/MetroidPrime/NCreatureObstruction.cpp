#include "MetroidPrime/NCreatureObstruction.hpp"

#include "Kyoto/Math/CLineSeg.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CCreatureEvadeBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreaturePositioningGOC.hpp"
#include "MetroidPrime/Components/CFactionGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "rstl/algorithm.hpp"

// Where the entity is, or where it is going to be when it evades.
static inline bool GetReservation(const CStateManager& mgr, const CEntityGOC& entity,
                                  CCreaturePositioningManagerGOC::SReservedPosition& out) {
  const CCreatureEvadeBehaviorGOC* const evade =
      FindComponent< CCreatureEvadeBehaviorGOC >(mgr, entity, kGOC_CreatureEvadeBehavior);
  if (evade == nullptr || !evade->IsInEvade()) {
    return false;
  }
  const CCreaturePositioningGOC* const positioning =
      FindComponent< CCreaturePositioningGOC >(mgr, entity, kGOC_CreaturePositioning);
  return positioning != nullptr && positioning->FindReservationForOwner(mgr, out);
}

template < class TOptions >
static inline bool IsIgnored(const TOptions& options, const CEntityGOC& entity) {
  return !entity.IsReallyActive() ||
         rstl::find(options.mIgnored.begin(), options.mIgnored.end(), entity.GetUniqueId()) != options.mIgnored.end();
}

static inline void GetPositionAndRadius(const CStateManager& mgr, const CEntityGOC& entity, CVector3f& position, float& radius) {
  position = entity.Placement().mTranslation;
  CCreaturePositioningManagerGOC::SReservedPosition reserved;
  reserved.mOwnerId = kInvalidUniqueId;
  reserved.mRadius = 0.f;
  if (GetReservation(mgr, entity, reserved)) {
    position = reserved.mPosition;
    radius = reserved.mRadius;
  } else {
    radius = NActorTargeting::GetEntityRadius(mgr, entity);
  }
}

static bool ObstructsPath(const CStateManager& mgr, const NCreatureObstruction::SObstructedPathQueryOptions& options,
                          const CEntityGOC& entity, const CLineSeg& line, const CVector3f& direction, float length) {
  if (IsIgnored(options, entity)) {
    return false;
  }
  CVector3f position;
  float radius;
  GetPositionAndRadius(mgr, entity, position, radius);
  const CVector3f offset = position - options.mStart;
  if (CVector3f::Dot(offset, direction) < 0.f) {
    return false;
  }
  const float farthest = radius + (options.mRadius + length);
  if (offset.MagSquared() > farthest * farthest) {
    return false;
  }
  const float reach = radius + options.mRadius;
  return (line.GetClosestPoint(position) - position).MagSquared() <= reach * reach;
}

static bool ObstructsPoint(const CStateManager& mgr, const NCreatureObstruction::SObstructedPointQueryOptions& options,
                           const CEntityGOC& entity) {
  if (IsIgnored(options, entity)) {
    return false;
  }
  CVector3f position;
  float radius;
  GetPositionAndRadius(mgr, entity, position, radius);
  const float reach = radius + options.mRadius;
  return (position - options.mPosition).MagSquared() <= reach * reach;
}

bool NCreatureObstruction::IsPathObstructed(const CStateManager& mgr, const SObstructedPathQueryOptions& options) {
  const CVector3f offset = options.mEnd - options.mStart;
  if (!offset.IsNormalizable()) {
    return false;
  }
  const CLineSeg line(options.mStart, options.mEnd);
  const float length = offset.Magnitude();
  const CVector3f direction = offset * (1.f / length);
  if (options.mFactions.AnyMatchingSetBits(NFaction::NonPlayer(mgr))) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
      if (!list) {
        continue;
      }
      const CCreatureBaseGOC* next;
      for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
           creature != nullptr; creature = next) {
        next = creature->GetNextCreature();
        const CEntityGOC& entity = *creature->EntityGOC();
        if (options.mFactions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), entity)) &&
            ObstructsPath(mgr, options, entity, line, direction, length)) {
          return true;
        }
      }
    }
  }
  if (options.mFactions.AnyMatchingSetBits(NFaction::Player(mgr))) {
    const CEntityGOC* const player = mgr.GameData()->GetPlayer();
    return player != nullptr && ObstructsPath(mgr, options, *player, line, direction, length);
  }
  return false;
}

bool NCreatureObstruction::IsPointObstructed(const CStateManager& mgr, const SObstructedPointQueryOptions& options) {
  if (options.mFactions.AnyMatchingSetBits(NFaction::NonPlayer(mgr))) {
    for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
         mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
      if (!list) {
        continue;
      }
      const CCreatureBaseGOC* next;
      for (const CCreatureBaseGOC* creature = static_cast< const TCreatureBaseList& >(*list).GetObjects().first();
           creature != nullptr; creature = next) {
        next = creature->GetNextCreature();
        const CEntityGOC& entity = *creature->EntityGOC();
        if (options.mFactions.AnyMatchingSetBits(NFaction::GetFactions(mgr.GetObjectManager(), entity)) &&
            ObstructsPoint(mgr, options, entity)) {
          return true;
        }
      }
    }
  }
  if (options.mFactions.AnyMatchingSetBits(NFaction::Player(mgr))) {
    const CEntityGOC* const player = mgr.GameData()->GetPlayer();
    return player != nullptr && ObstructsPoint(mgr, options, *player);
  }
  return false;
}
