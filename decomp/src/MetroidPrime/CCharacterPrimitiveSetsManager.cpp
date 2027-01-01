#include "MetroidPrime/CCharacterPrimitiveSetsManager.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Animation/CAnimCollisionPrimData.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharInfo.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesCollisionGOC.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/new.hpp"
#include "rstl/reserve_by_doubling.hpp"

CCharacterPrimitiveSetsManager::CCharacterPrimitiveSetsManager(CTraceObjectGOC* trace, CEntityGOC& entity, CChar& chr)
: mEntity(entity), mChar(chr), mNextId(0), mSuspended(false) {}

CCharacterPrimitiveSetsManager::~CCharacterPrimitiveSetsManager() {}

void CCharacterPrimitiveSetsManager::ReserveNumberOfPrimitiveSets(uint count) {
  mSets.reserve(count);
  mWasActive = rstl::bit_vector< rstl::vector< uint > >(count, false);
}

void CCharacterPrimitiveSetsManager::Shutdown(CStateManager& mgr) {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    set->Destroy(mgr);
  }
}

uchar CCharacterPrimitiveSetsManager::AddPrimitiveSet(
    CStateManager& mgr, const rstl::string& name, CCharacterPrimitiveSet::ECollisionInteraction interaction,
    const SLdrCommonTouchData& touchData, CCharacterPrimitiveSet::EIgnoreListMode ignoreListMode,
    float ignoreOtherEntityTime, const rstl::optional_object< float, true >& ignoreTime,
    CCharacterPrimitiveSet::ECanBeRidden canBeRidden, const rstl::string& scaleNode) {
  const CAnimCollisionPrimData* const collision = mChar.GetInfo()->GetCollision().get();
  if (collision == nullptr) {
    return kNoSet;
  }
  rstl::vector< rstl::ncrc_ptr< CAnimCollisionPrimInst > > prims;
  collision->BuildCollisionSet(name, prims);
  if (prims.empty()) {
    return kNoSet;
  }
  const int node = scaleNode.empty() ? -1 : mChar.GetNodeId(scaleNode, NAnim::EAttrSpace(3));
  const rstl::ncrc_ptr< CCharacterPrimitiveSet > set = rstl::make_ncrc_ptr< CCharacterPrimitiveSet >(
      mgr, mEntity, mChar, prims, interaction, touchData, mNextId, name, canBeRidden, node, ignoreListMode,
      ignoreOtherEntityTime, ignoreTime);
  ++mNextId;
  rstl::reserve_by_doubling_for_push_back(mSets);
  mSets.insert_into(rstl::lower_bound(mSets.begin(), mSets.end(), set->GetId(), SSetOrder()), 1,
                    rstl::const_counting_iterator< rstl::ncrc_ptr< CCharacterPrimitiveSet > >(&set, 0));
  return set->GetId();
}

void CCharacterPrimitiveSetsManager::Resume(CStateManager& mgr) {
  if (mSuspended) {
    for (int i = 0; i < mSets.size(); ++i) {
      CCharacterPrimitiveSet& set = *mSets[i];
      if (!set.IsActive() && mWasActive[i]) {
        set.SetActive(mgr, mChar, true);
      }
      mWasActive.set(i, false);
    }
    mSuspended = false;
  }
}

void CCharacterPrimitiveSetsManager::Suspend(CStateManager& mgr) {
  if (!mSuspended) {
    for (int i = 0; i < mSets.size(); ++i) {
      CCharacterPrimitiveSet& set = *mSets[i];
      mWasActive.set(i, set.IsActive());
      set.SetActive(mgr, mChar, false);
    }
    mSuspended = true;
  }
}

uchar CCharacterPrimitiveSetsManager::GetPrimitiveSetIdByName(const CStringCRC32& name) const {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    if (set->GetName() == name) {
      return set->GetId();
    }
  }
  return kNoSet;
}

bool CCharacterPrimitiveSetsManager::HasPrimitiveSetWithName(const CStringCRC32& name) const {
  return GetPrimitiveSetIdByName(name) != kNoSet;
}

CCharacterPrimitiveSetsManager::SRange CCharacterPrimitiveSetsManager::FindSets(uchar set) const {
  if (set == kAllSets) {
    return SRange(0, ulong(long(mSets.size())));
  }
  const TSets::const_iterator it = rstl::binary_find(mSets.begin(), mSets.end(), set, SSetOrder());
  if (it == mSets.end()) {
    return SRange(0, 0);
  }
  const ulong index = it - mSets.begin();
  return SRange(index, index + 1);
}

void CCharacterPrimitiveSetsManager::ActivateSet(CStateManager& mgr, uchar set) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    if (mSuspended) {
      mWasActive.set(i, true);
    } else {
      mSets[i]->SetActive(mgr, mChar, true);
    }
  }
}

void CCharacterPrimitiveSetsManager::ActivateSet(CStateManager& mgr, const CStringCRC32& name) {
  const uchar set = GetPrimitiveSetIdByName(name);
  if (set != kNoSet) {
    ActivateSet(mgr, set);
  }
}

void CCharacterPrimitiveSetsManager::DeactivateSet(CStateManager& mgr, uchar set) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    if (mSuspended) {
      mWasActive.set(i, false);
    } else {
      mSets[i]->SetActive(mgr, mChar, false);
    }
  }
}

void CCharacterPrimitiveSetsManager::DeactivateSet(CStateManager& mgr, const CStringCRC32& name) {
  const uchar set = GetPrimitiveSetIdByName(name);
  if (set != kNoSet) {
    DeactivateSet(mgr, set);
  }
}

bool CCharacterPrimitiveSetsManager::IsSetActive(uchar set) const {
  if (mSuspended) {
    return false;
  }
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    if (mSets[i]->IsActive()) {
      return true;
    }
  }
  return false;
}

bool CCharacterPrimitiveSetsManager::IsSetActive(const CStringCRC32& name) const {
  const uchar set = GetPrimitiveSetIdByName(name);
  return set != kNoSet && IsSetActive(set);
}

void CCharacterPrimitiveSetsManager::SetIgnoreListEnabled(uchar set, bool enabled) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    mSets[i]->SetIgnoreListEnabled(enabled);
  }
}

bool CCharacterPrimitiveSetsManager::IsIgnoreListEnabled(uchar set) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    if (mSets[i]->IsIgnoreListEnabled()) {
      return true;
    }
  }
  return false;
}

bool CCharacterPrimitiveSetsManager::IsInIgnoreList(uchar set, TUniqueId id) const {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    const CCharacterPrimitiveSet& at = *mSets[i];
    if (at.IsIgnoreListEnabled() && at.IsInIgnoreList(id)) {
      return true;
    }
  }
  return false;
}

void CCharacterPrimitiveSetsManager::AddToIgnoreList(uchar set, TUniqueId id) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    CCharacterPrimitiveSet& at = *mSets[i];
    if (at.IsIgnoreListEnabled()) {
      at.AddToIgnoreList(id);
    }
  }
}

void CCharacterPrimitiveSetsManager::SetTargetEntityId(uchar set, TUniqueId id) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    mSets[i]->SetTargetEntityId(id);
  }
}

void CCharacterPrimitiveSetsManager::Update(CStateManager& mgr, float dt,
                                            CCharacterPrimitiveSet::ECollisionInteraction interaction) {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    set->Update(mgr, dt, interaction, mChar);
  }
}

void CCharacterPrimitiveSetsManager::PostPhysicsUpdate(CStateManager& mgr, float dt) {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    set->PostPhysicsUpdate(mgr, dt);
  }
}

void CCharacterPrimitiveSetsManager::SetCollisionMaterial(CStateManager& mgr, uchar set,
                                                          const CCollisionMaterial& material) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    mSets[i]->SetCollisionMaterial(mgr, material);
  }
}

void CCharacterPrimitiveSetsManager::SetCollisionFilter(CStateManager& mgr, uchar set,
                                                        const rstl::rc_ptr< ICollisionFilter >& filter) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    mSets[i]->SetCollisionFilter(mgr, filter);
  }
}

void CCharacterPrimitiveSetsManager::SetCanBeRidden(CStateManager& mgr, uchar set, bool canBeRidden) {
  const SRange range = FindSets(set);
  for (ulong i = range.mBegin; i != range.mEnd; ++i) {
    mSets[i]->SetCanBeRidden(mgr, canBeRidden);
  }
}

void CCharacterPrimitiveSetsManager::EvaluateCollisionResolutionResponse(
    CStateManager& mgr, const TPhysicsObjectId& id, const CCollisionInfoList& list, CCollisionInfoList& out,
    const CCollisionInfo& info, ITouchableGOC& other) {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    if (set->HasPhysicsObjectId(id)) {
      set->EvaluateCollisionResolutionResponse(mgr, id, list, out, info, other);
      return;
    }
  }
}

void CCharacterPrimitiveSetsManager::CollidedWith(CStateManager& mgr, CCharacterPrimitivesCollisionGOC& collision,
                                                  const CCollisionInfoList& list) {
  for (const CCollisionInfo& info : list.GetInfos()) {
    for (int i = 0; i < info.GetImpactCount(); ++i) {
      const CCollisionContact& contact = info.GetImpact(list, i).GetContact(collision.GetUniqueId());
      for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
        if (set->HasPhysicsObjectId(contact.GetPhysicsObjectId())) {
          set->CollidedWith(mgr, contact.GetPhysicsObjectId(), list);
          return;
        }
      }
    }
  }
}

bool CCharacterPrimitiveSetsManager::ApplyDamage(
    CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info, CDamageResult& result,
    rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& sets) {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    if (set->IsActive() && set->HasUniqueId(parms.mTargetId)) {
      const CCharacterPrimitiveSet::SCharacterPrimitiveSetIds ids(parms.mTargetId, set->GetId());
      if (rstl::find(sets.begin(), sets.end(), ids) == sets.end()) {
        sets.push_back(ids);
        set->ApplyDamage(mgr, parms, info, result);
      }
      return true;
    }
  }
  return false;
}

uchar CCharacterPrimitiveSetsManager::GetPrimitiveSetIdContainingPrimitive(TUniqueId id) const {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    if (set->IsActive() && set->HasUniqueId(id)) {
      return set->GetId();
    }
  }
  return kNoSet;
}

uchar CCharacterPrimitiveSetsManager::GetPrimitiveSetIdForPhysicsObjectId(TPhysicsObjectId id) const {
  for (const rstl::ncrc_ptr< CCharacterPrimitiveSet >& set : mSets) {
    if (set->IsActive() && set->HasPhysicsObjectId(id)) {
      return set->GetId();
    }
  }
  return kNoSet;
}

void CCharacterPrimitiveSetsManager::ConnectBoundsUpdatedCallback(
    uchar set, const TFunctorR< void, CStateManager&, const CAABox& >& callback) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->SetBoundsUpdatedCallback(callback);
  }
}

void CCharacterPrimitiveSetsManager::ConnectTouchCallback(
    uchar set, const TFunctorR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& >& callback) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->ConnectTouchCallback(callback);
  }
}

void CCharacterPrimitiveSetsManager::ConnectCollidedWithCallback(
    uchar set, const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, ITouchableGOC&,
                                const CCollisionInfoList& >& callback) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->ConnectCollidedWithCallback(callback);
  }
}

void CCharacterPrimitiveSetsManager::ConnectApplyDamageCallback(
    uchar set, const TFunctorR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&, const CDamageInfo&,
                                CDamageResult& >& callback) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->ConnectApplyDamageCallback(callback);
  }
}

void CCharacterPrimitiveSetsManager::ConnectEvaluateCollisionResolutionResponseCallback(
    uchar set, const TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, const CCollisionInfoList&,
                                CCollisionInfoList&, const CCollisionInfo&, ITouchableGOC&, ITouchableGOC& >& callback) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->ConnectEvaluateCollisionResolutionResponseCallback(callback);
  }
}

void CCharacterPrimitiveSetsManager::ConnectGetOptionalDamageInfoFunctor(
    uchar set, const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor) {
  const SRange range = FindSets(set);
  if (!range.empty()) {
    mSets[range.mBegin]->ConnectGetDamageInfoFunctor(functor);
  }
}

CTouchSetGOC* CCharacterPrimitiveSetsManager::TouchSetGOC(uchar set) {
  const SRange range = FindSets(set);
  return range.empty() ? nullptr : mSets[range.mBegin]->TouchSetGOC();
}

const CTouchSetGOC* CCharacterPrimitiveSetsManager::GetTouchSetGOC(uchar set) const {
  const SRange range = FindSets(set);
  return range.empty() ? nullptr : mSets[range.mBegin]->TouchSetGOC();
}

CCharacterPrimitivesCollisionGOC* CCharacterPrimitiveSetsManager::CollisionGOC(uchar set) {
  const SRange range = FindSets(set);
  return range.empty() ? nullptr : mSets[range.mBegin]->CollisionGOC();
}

const CPhysicsObject* CCharacterPrimitiveSetsManager::GetPrimitiveSetPhysicsObject(const CStateManager& mgr,
                                                                                  uchar set) const {
  const SRange range = FindSets(set);
  return range.empty() ? nullptr : mSets[range.mBegin]->GetPhysicsObject(mgr);
}
