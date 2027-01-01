#include "MetroidPrime/Enemies/CPatternedCollisionManagerMP1.hpp"

#include "Collision/CMaterialFilterMP1.hpp"
#include "MetroidPrime/CCollisionActorMP1.hpp"
#include "MetroidPrime/CDamageInfoMP1.hpp"
#include "MetroidPrime/CDamageVulnerabilityMP1.hpp"
#include "MetroidPrime/CHealthInfoMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Enemies/CPatternedMP1.hpp"
#include "MetroidPrime/SJointCollisionDescriptionMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

static inline CCollisionActorMP1* ActorOf(CStateManager& mgr, const CCollisionActorManagerMP1& manager, uint index) {
  return TCastToPtr< CCollisionActorMP1 >(
      GameLogicMP1(mgr).ObjectById(manager.GetCollisionDescFromIndex(index).mActorId));
}

CPatternedCollisionManagerMP1::SCollisionSet::SCollisionSet(const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager,
                                                            CCollisionActorManagerMP1::EUpdateOptions options,
                                                            uchar id, EActivationState state)
: mManager(manager), mUpdateOptions(options), mId(id), mState(state) {}

CPatternedCollisionManagerMP1::SCollisionSet::~SCollisionSet() {}

CPatternedCollisionManagerMP1::SDamageMessageInfo::SDamageMessageInfo(int a, TUniqueId b) : x0_(a), x4_(b) {}

CPatternedCollisionManagerMP1::CPatternedCollisionManagerMP1() : mNextId(0) {}

CPatternedCollisionManagerMP1::~CPatternedCollisionManagerMP1() {}

uchar CPatternedCollisionManagerMP1::AddCollisionSet(const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager,
                                                     CCollisionActorManagerMP1::EUpdateOptions options) {
  const EActivationState state = manager->GetActive() ? kAS_Active : kAS_Suspended;
  const uchar id = mNextId;
  ++mNextId;
  mSets.reserve(mSets.size() + 1);
  mSets.push_back(SCollisionSet(manager, options, id, state));
  return id;
}

void CPatternedCollisionManagerMP1::AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) {
  switch (msg) {
  case kSM_Touched:
  case kSM_Damage:
  case kSM_InvulnDamage:
  case kSM_Unknown49: {
    if (mSets.empty()) {
      break;
    }
    CCollisionActorMP1* actor = TCastToPtr< CCollisionActorMP1 >(GameLogicMP1(mgr).ObjectById(sender));
    if (actor == nullptr) {
      break;
    }
    const uchar set = FindCollisionActor(sender);
    if (set == kNoSet || set == kAllSets) {
      break;
    }
    const CCollisionActorManagerMP1* manager = GetCollisionActorManager(set);
    if (manager == nullptr) {
      break;
    }
    CPatternedMP1* owner = TCastToPtr< CPatternedMP1 >(GameLogicMP1(mgr).ObjectById(manager->GetOwnerId()));
    if (owner == nullptr) {
      break;
    }
    if (msg == kSM_Touched) {
      owner->CollisionActorCollided(mgr, set, *actor, msg, sender);
      break;
    }
    const bool again = !AcceptDamageMessage(0, actor->GetLastTouchedObject());
    if (msg == kSM_Damage) {
      owner->CollisionActorDamaged(mgr, set, *actor, msg, sender, actor->GetLastDamage(), actor->GetLastDamageInfo(),
                                   again);
    } else {
      owner->CollisionActorResistedOrReflectedDamage(mgr, set, *actor, msg, sender);
    }
    break;
  }
  case kSM_Activate:
    for (int i = 0; i < mSets.size(); ++i) {
      if (GetActivationState(mSets[i].mId) == kAS_Suspended) {
        Activate(mgr, mSets[i].mId);
      }
    }
    break;
  case kSM_Deactivate:
    for (int i = 0; i < mSets.size(); ++i) {
      if (GetActivationState(mSets[i].mId) == kAS_Active) {
        Suspend(mgr, mSets[i].mId);
      }
    }
    break;
  case kSM_Deleted:
    Destroy(mgr);
    break;
  case kSM_SuspendedMove:
    ProcessAIUpdateDisabled(mgr);
    break;
  default:
    break;
  }
}

CPatternedCollisionManagerMP1::EActivationState CPatternedCollisionManagerMP1::GetActivationState(uchar set) const {
  const SCollisionSet* one = GetOneSet(set);
  return one != nullptr ? one->mState : kAS_Invalid;
}

void CPatternedCollisionManagerMP1::Activate(CStateManager& mgr, uchar set) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->SetActive(mgr, true);
    mSets[i].mState = kAS_Active;
  }
}

void CPatternedCollisionManagerMP1::Suspend(CStateManager& mgr, uchar set) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->SetActive(mgr, false);
    mSets[i].mState = kAS_Suspended;
  }
}

void CPatternedCollisionManagerMP1::Destroy(CStateManager& mgr) {
  for (int i = 0, n = mSets.size(); i != n; ++i) {
    mSets[i].mManager->Destroy(mgr);
  }
  mSets.clear();
}

void CPatternedCollisionManagerMP1::ProcessAIUpdateDisabled(CStateManager& mgr) {
  for (int i = 0; i < mSets.size(); ++i) {
    mSets[i].mManager->ProcessAIUpdateDisabled(mgr);
  }
}

uchar CPatternedCollisionManagerMP1::FindCollisionActor(TUniqueId actor) const {
  for (rstl::vector< SCollisionSet >::const_iterator it = mSets.begin(); it != mSets.end(); ++it) {
    const CCollisionActorManagerMP1* manager = it->mManager.get();
    for (uint i = 0; i < manager->GetNumCollisionActors(); ++i) {
      if (manager->GetCollisionDescFromIndex(i).mActorId == actor) {
        return it->mId;
      }
    }
  }
  return kNoSet;
}

const CCollisionActorManagerMP1* CPatternedCollisionManagerMP1::GetCollisionActorManager(uchar set) const {
  const SCollisionSet* one = GetOneSet(set);
  return one != nullptr ? one->mManager.get() : nullptr;
}

bool CPatternedCollisionManagerMP1::AcceptDamageMessage(int a, TUniqueId b) {
  const SDamageMessageInfo info(a, b);
  typedef rstl::listpool< SDamageMessageInfo, 4 > TMessages;
  for (TMessages::iterator it = mDamageMessages.begin(); it != mDamageMessages.end(); ++it) {
    if (it->x4_ == b && it->x0_ == a) {
      return false;
    }
  }
  mDamageMessages.push_back(info);
  return true;
}

void CPatternedCollisionManagerMP1::Remove(CStateManager& mgr, uchar set) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->Destroy(mgr);
  }
  if (set == kAllSets) {
    mSets.clear();
  } else {
    for (int i = sets.mEnd; i != sets.mBegin; --i) {
      mSets.erase(mSets.begin() + (i - 1));
    }
  }
}

CPatternedCollisionManagerMP1::SSetRange CPatternedCollisionManagerMP1::FindSets(uchar set) const {
  SSetRange sets;
  if (set == kAllSets) {
    sets.mBegin = 0;
    sets.mEnd = mSets.size();
    return sets;
  }
  const rstl::vector< SCollisionSet >::const_iterator it =
      rstl::binary_find(mSets.begin(), mSets.end(), set, SSetById());
  if (it == mSets.end()) {
    sets.mBegin = 0;
    sets.mEnd = 0;
    return sets;
  }
  sets.mBegin = it - mSets.begin();
  sets.mEnd = sets.mBegin + 1;
  return sets;
}

void CPatternedCollisionManagerMP1::SetPhysicsActive(CStateManager& mgr, bool active, uchar set) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->SetPhysicsActive(mgr, active);
  }
}

bool CPatternedCollisionManagerMP1::GetPhysicsActive(uchar set) const {
  const SCollisionSet* one = GetOneSet(set);
  return one != nullptr ? one->mManager->GetPhysicsActive() : false;
}

void CPatternedCollisionManagerMP1::Deactivate(CStateManager& mgr, uchar set) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->SetActive(mgr, false);
    mSets[i].mState = kAS_Off;
  }
}

void CPatternedCollisionManagerMP1::Update(CStateManager& mgr, float dt) {
  mDamageMessages.clear();
  for (rstl::vector< SCollisionSet >::iterator it = mSets.begin(); it != mSets.end(); ++it) {
    if (it->mManager->GetPhysicsActive()) {
      it->mManager->Update(dt, mgr, it->mUpdateOptions);
    }
  }
}

uint CPatternedCollisionManagerMP1::GetNumCollisionActors(uchar set) const {
  const SSetRange sets = FindSets(set);
  uint num = 0;
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    num += mSets[i].mManager->GetNumCollisionActors();
  }
  return num;
}

// The index goes on from one set to the next.
CCollisionActorMP1* CPatternedCollisionManagerMP1::CollisionActor(CStateManager& mgr, uint index, uchar set) {
  const SSetRange sets = FindSets(set);
  uint before = 0;
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const CCollisionActorManagerMP1& manager = *mSets[i].mManager;
    if (index <= before + manager.GetNumCollisionActors() - 1) {
      return ActorOf(mgr, manager, index - before);
    }
    before += manager.GetNumCollisionActors();
  }
  return nullptr;
}

const CCollisionActorMP1* CPatternedCollisionManagerMP1::GetCollisionActor(const CStateManager& mgr, uint index,
                                                                           uchar set) const {
  return const_cast< CPatternedCollisionManagerMP1* >(this)->CollisionActor(const_cast< CStateManager& >(mgr), index,
                                                                            set);
}

CCollisionActorManagerMP1* CPatternedCollisionManagerMP1::CollisionActorManager(uchar set) {
  const SCollisionSet* one = FindOneSet(set);
  return one != nullptr ? one->mManager.get() : nullptr;
}

CPatternedCollisionManagerMP1::SCollisionSet* CPatternedCollisionManagerMP1::FindOneSet(uchar set) {
  if (set == kAllSets) {
    return nullptr;
  }
  const rstl::vector< SCollisionSet >::iterator it =
      rstl::binary_find(mSets.begin(), mSets.end(), set, SSetById());
  return it != mSets.end() ? &*it : nullptr;
}

void CPatternedCollisionManagerMP1::SetCollisionSetUpdateOption(CCollisionActorManagerMP1::EUpdateOptions options,
                                                                uchar set) {
  for (rstl::vector< SCollisionSet >::iterator it = mSets.begin(); it != mSets.end(); ++it) {
    if (set == kAllSets) {
      it->mUpdateOptions = options;
    } else if (it->mId == set) {
      it->mUpdateOptions = options;
      break;
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetVulnerability(CStateManager& mgr, uchar set,
                                                                 const CDamageVulnerabilityMP1& vulnerability) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        actor->SetDamageVulnerability(vulnerability);
      }
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetHealth(CStateManager& mgr, uchar set,
                                                          const CHealthInfoMP1& health) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        *actor->HealthInfo(mgr) = health;
      }
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetMaterial(CStateManager& mgr, uchar set, EMaterialTypesMP1 material,
                                                            EMaterialAdd add) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        switch (add) {
        case kMA_Add:
          actor->AddMaterial(material, mgr);
          break;
        case kMA_Remove:
          actor->RemoveMaterial(material, mgr);
          break;
        }
      }
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetMaterials(CStateManager& mgr, uchar set,
                                                             const CMaterialListMP1& materials, EMaterialAdd add) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        CMaterialListMP1 list = actor->GetMaterialList();
        switch (add) {
        case kMA_Add:
          list.Add(materials);
          break;
        case kMA_Remove:
          list.Remove(materials);
          break;
        }
        actor->SetMaterialList(mgr, list);
      }
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetMaterialFilterExclude(CStateManager& mgr, uchar set,
                                                                         const CMaterialListMP1& materials,
                                                                         EMaterialAdd add) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    CMaterialFilterMP1 filter = mSets[i].mManager->GetMaterialFilter(mgr);
    if (add == kMA_Add) {
      filter.ExcludeList().Add(materials);
    } else {
      filter.ExcludeList().Remove(materials);
    }
    mSets[i].mManager->SetMaterialFilter(mgr, filter);
  }
}

void CPatternedCollisionManagerMP1::SetMaterialFilterExclude(CStateManager& mgr, const CMaterialListMP1& materials,
                                                             EMaterialAdd add) {
  for (int i = 0; i < mSets.size(); ++i) {
    SetCollisionSetMaterialFilterExclude(mgr, mSets[i].mId, materials, add);
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetMaterialFilter(CStateManager& mgr, uchar set,
                                                                  const CMaterialFilterMP1& filter) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    mSets[i].mManager->SetMaterialFilter(mgr, filter);
  }
}

void CPatternedCollisionManagerMP1::SetMaterialFilter(CStateManager& mgr, const CMaterialFilterMP1& filter) {
  for (int i = 0; i < mSets.size(); ++i) {
    SetCollisionSetMaterialFilter(mgr, mSets[i].mId, filter);
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetExtendedTouchBounds(CStateManager& mgr, uchar set,
                                                                       const CVector3f& bounds) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        actor->SetExtendedTouchBounds(bounds);
      }
    }
  }
}

void CPatternedCollisionManagerMP1::SetCollisionSetIgnoreLineOfSightWhenExcludingSelf(CStateManager& mgr, uchar set,
                                                                                      bool ignore) {
  const SSetRange sets = FindSets(set);
  for (int i = sets.mBegin; i != sets.mEnd; ++i) {
    const rstl::auto_ptr< CCollisionActorManagerMP1 >& manager = mSets[i].mManager;
    for (uint j = 0; j < manager->GetNumCollisionActors(); ++j) {
      if (CCollisionActorMP1* actor = ActorOf(mgr, *manager, j)) {
        actor->SetIgnoreLineOfSightWhenExcludingSelf(ignore);
      }
    }
  }
}
