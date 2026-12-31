#include "MetroidPrime/Components/CCoverPointGOC.hpp"

#include "Collision/CCollisionMaterial.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAIPostOwnerGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureDeployActionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureRangedCombatBehaviorGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/IGameObjectSmallList.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCover.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NFaction.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIPostCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRangedCombatBehavior.hpp"
#include "MetroidPrime/TGameObjectIterator.hpp"

static const CCollisionFilterList skLineOfSightInclude(0x10000);
static const CCollisionFilterList skLineOfSightExclude(0x100029);

static const float skCoverHeights[] = {2.5f, 1.f}; // by ELdrCoverType
static const float skLongestTime = 1000.f;
static const float skAIInterestTime = 2.f; // how long it stays up to date after somebody asked

COMPONENT_CASTS_SOURCE(CCoverPointGOC, 0xc0366dc7)

COMPONENT_TYPE_SOURCE(CCoverPointGOC, 0xc0366dc7)

void CCoverPointGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xdbd44c30:
    OnAction_ForceBuddySelect(mgr, msg);
    break;
  }
}

void CCoverPointGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CoverPoints)->RemoveObject(*this);
  mThinkSlot.Disconnect();
  CancelUpdateRequest(mgr);
}

void CCoverPointGOC::OnAction_ForceBuddySelect(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  if (CGameObjectComponent* const buddy = mgr.ObjectManager().ComponentById(mgr.GameData()->GetBuddyId())) {
    if (buddy->EntityGOC() != nullptr) {
      NCover::ForceEntityToSelectCoverPoint(mgr, *buddy->EntityGOC(), *this);
    }
  }
}

CCoverPointGOC::CCoverPointGOC(SGOComponentInfo& info)
: IAIPostGOC(info)
, mThinkSlot(this, &CCoverPointGOC::Think)
, mFactions(Properties< SLdrCoverPoint >().mFactionFlags.mFactions)
, mOwnerEntityId(kInvalidUniqueId)
, mLineOfSightFilter(CIncludeCollisionFilter(skLineOfSightInclude), CExcludeCollisionFilter(skLineOfSightExclude))
, mTimeSinceUpdate(skLongestTime)
, mTimeSinceAIInterest(skLongestTime) {}

void CCoverPointGOC::Think(CStateManager& mgr, float dt) {
  mTimeSinceUpdate = CMath::FastMin(mTimeSinceUpdate + dt, skLongestTime);
  mTimeSinceAIInterest = CMath::FastMin(mTimeSinceAIInterest + dt, skLongestTime);
  if (mOwnerEntityId != kInvalidUniqueId) {
    const CGameObjectComponent* const owner = mgr.GetObjectManager().GetComponentById(mOwnerEntityId);
    if (owner == nullptr || owner->EntityGOC() == nullptr || !owner->EntityGOC()->IsReallyActive()) {
      mOwnerEntityId = kInvalidUniqueId;
      UpdateThinkSlot();
    }
  }
  if (!ShouldThink()) {
    mThinkSlot.SetActive(false);
    mTimeSinceUpdate = skLongestTime;
  } else if (EntityGOC()->GetAreaId() == mgr.AreaManager()->GetCurrentAreaId()) {
    TryUpdateLineOfSight(mgr);
  }
}

CCoverPointGOC::~CCoverPointGOC() {}

void CCoverPointGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkSlot();
}

void CCoverPointGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  UpdateThinkSlot();
}

bool CCoverPointGOC::ShouldThink() const {
  if (!IsReallyActive()) {
    return false;
  }
  return mTimeSinceAIInterest < skAIInterestTime || mOwnerEntityId != kInvalidUniqueId;
}

void CCoverPointGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    EntityGOC()
        ->GetArea()
        ->GameObjectSmallList(NGameObjectList::kSL_CoverPoints)
        ->AddObject(mgr.ObjectManager(), *this, false);
  }
}

void CCoverPointGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  UpdateThinkSlot();
  IGameObjectSmallList* const list = EntityGOC()->GetArea()->GameObjectSmallList(NGameObjectList::kSL_CoverPoints);
  if (active) {
    list->UpdateObjectInList(mgr.ObjectManager(), *this, NGameObjectList::EUpdate(1));
  } else {
    list->RemoveObject(*this);
  }
}

void CCoverPointGOC::CancelUpdateRequest(CStateManager& mgr) {
  if (mUpdateRequest.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mUpdateRequest);
    mUpdateRequest.clear();
  }
}

bool CCoverPointGOC::TryReserve(CStateManager& mgr, const CEntityGOC& entity) {
  if (mOwnerEntityId != kInvalidUniqueId && mOwnerEntityId != entity.GetUniqueId()) {
    // Whoever has it gives it up.
    CGameObjectComponent* const owner = mgr.ObjectManager().ComponentById(mOwnerEntityId);
    if (owner == nullptr || owner->EntityGOC() == nullptr) {
      return false;
    }
    if (CAIPostOwnerGOC* const postOwner =
            FindComponent< CAIPostOwnerGOC >(mgr, *owner->EntityGOC(), kGOC_AIPostOwner)) {
      postOwner->ReleasePost(mgr);
    }
  }
  mOwnerEntityId = entity.GetUniqueId();
  UpdateThinkSlot();
  return true;
}

bool CCoverPointGOC::IsReserved() const {
  return mOwnerEntityId != kInvalidUniqueId;
}

bool CCoverPointGOC::IsReservedBy(TUniqueId id) const {
  return mOwnerEntityId == id;
}

void CCoverPointGOC::Release(TUniqueId id) {
  if (mOwnerEntityId == id) {
    mOwnerEntityId = kInvalidUniqueId;
    UpdateThinkSlot();
  }
}

void CCoverPointGOC::TryUpdateLineOfSight(CStateManager& mgr) {
  if (!mUpdateRequest.valid() || mUpdateRequest->IsExpired(mgr)) {
    mUpdateRequest = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(EntityGOC()->GetUniqueId(), mgr,
                                                                              kAITT_UpdateCoverPoint, 0.f, 0.5f);
  }
  if (mUpdateRequest.valid() && mUpdateRequest->TryExecute(mgr)) {
    UpdateLineOfSight(mgr);
  }
}

CVector3f CCoverPointGOC::GetCoverSafePosition() const {
  return EntityGOC()->Placement().mTranslation + CVector3f(0.f, 1.f, 0.f) * skCoverHeights[GetCoverType()];
}

void CCoverPointGOC::UpdateLineOfSight(const CStateManager& mgr) {
  mTimeSinceUpdate = 0.f;
  mUpdateRequest.clear();
  mEntitiesInSight.clear();
  const CVector3f position = GetCoverSafePosition();
  rstl::growable_reserved_vector< const CEntityGOC*, 32 > entities;
  CAABox bounds(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
  bounds.AccumulateBounds(position);
  GatherRelevantLineOfSightEntities(mgr, entities, bounds);
  if (entities.size() == 0) {
    return;
  }
  static const CCollisionFilterList skExclude(9);
  static const CExcludeCollisionFilter skFilter(skExclude);
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), bounds, kInvalidPhysicsObjectId, skFilter, nearList);
  for (const CEntityGOC* const entity : entities) {
    const rstl::optional_object< CAABox > box = NEntityUtils::GetTouchBounds(*entity, mgr);
    if (box.valid()) {
      const CFixedLengthRay ray(box->GetCenterPoint(), position);
      if (NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), nearList, ray, mLineOfSightFilter) == 0) {
        mEntitiesInSight.reserve_by_double_for_push_back_if_overflowed();
        mEntitiesInSight.push_back(entity->GetUniqueId());
      }
    }
  }
}

void CCoverPointGOC::GatherRelevantLineOfSightEntities(
    const CStateManager& mgr, rstl::growable_reserved_vector< const CEntityGOC*, 32 >& entities, CAABox& bounds) const {
  const CVector3f position = GetCoverSafePosition();
  rstl::growable_reserved_vector< const CEntityGOC*, 32 > candidates;
  TGameObjectIterator< TCreatureBaseList > it(
      mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures));
  while (const CCreatureBaseGOC* const creature = it.Next()) {
    candidates.reserve_by_double_for_push_back_if_overflowed();
    candidates.push_back(creature->EntityGOC());
  }
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    candidates.reserve_by_double_for_push_back_if_overflowed();
    candidates.push_back(player);
  }
  for (const CEntityGOC* const entity : candidates) {
    if (!entity->IsReallyActive()) {
      continue;
    }
    if ((position - entity->Placement().mTranslation).MagSquared() > 2500.f) {
      continue;
    }
    if (!NActorTargeting::IsAlive(mgr, *entity)) {
      continue;
    }
    if (entity->HasAnyFlag(0x100)) {
      // Only creatures that shoot.
      if (const CCreatureRangedCombatBehaviorGOC* const ranged =
              FindComponent< CCreatureRangedCombatBehaviorGOC >(mgr, *entity, kGOC_CreatureRangedCombatBehavior)) {
        if (static_cast< const SLdrCreatureRangedCombatBehavior& >(ranged->GetProperties()).x8_.size() == 0) {
          continue;
        }
      } else {
        const CCreatureDeployActionBehaviorGOC* const deploy =
            FindComponent< CCreatureDeployActionBehaviorGOC >(mgr, *entity, kGOC_CreatureDeployActionBehavior);
        if (deploy == nullptr || !deploy->Getx329()) {
          continue;
        }
      }
    }
    const rstl::optional_object< CAABox > box = NEntityUtils::GetTouchBounds(*entity, mgr);
    if (box.valid()) {
      bounds.AccumulateBounds(box->GetCenterPoint());
      entities.reserve_by_double_for_push_back_if_overflowed();
      entities.push_back(entity);
    }
  }
}

bool CCoverPointGOC::HasBeenUpdatedRecently() const {
  return mTimeSinceUpdate < 1.f;
}

void CCoverPointGOC::NotifyAIInterested() {
  mTimeSinceAIInterest = 0.f;
  mThinkSlot.SetActive(IsReallyActive());
}

bool CCoverPointGOC::CanProvideCoverForEntity(const CStateManager& mgr, const CEntityGOC& entity) const {
  if (!HasBeenUpdatedRecently()) {
    return false;
  }
  for (const TUniqueId id : mEntitiesInSight) {
    if (id == entity.GetUniqueId()) {
      continue;
    }
    const CGameObjectComponent* const other = mgr.GetObjectManager().GetComponentById(id);
    if (other != nullptr && other->EntityGOC() != nullptr &&
        NFaction::HasResponseToAnyFaction(mgr.GetObjectManager(), *other->EntityGOC(), entity,
                                          NFaction::EResponse(0))) {
      return false;
    }
  }
  return true;
}

TUniqueId CCoverPointGOC::GetOwnerEntityId() const {
  return mOwnerEntityId;
}

const SLdrAIPostCommonData& CCoverPointGOC::GetCommonData() const {
  return Properties< SLdrCoverPoint >().mAIPostCommonData;
}

COMPONENT_CONSTRUCT(CCoverPointGOC)
COMPONENT_SIZE(CCoverPointGOC)
