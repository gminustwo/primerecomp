#include "MetroidPrime/CStateManagerObject.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "Kyoto/Threads/CThread.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NGeneration.hpp"
#include "MetroidPrime/SConnection.hpp"
#include "rstl/algorithm.hpp"

// What the graveyard and its job share.
struct SGraveyardJobData {
  explicit SGraveyardJobData(float timeLimit);

  float mTimeLimit; // seconds in one go
  CSpinLock mLock;
  rstl::blocked_queue< CGameObjectComponent*, 506 > mComponents;
};
CHECK_SIZEOF(SGraveyardJobData, 0x50);

SGraveyardJobData::SGraveyardJobData(float timeLimit) : mTimeLimit(timeLimit), mLock(32) {}

namespace {

// Takes the components of the graveyard apart while the game goes on.
class CGraveyardJob : public NJobSystem::CJob {
public:
  inline CGraveyardJob() : CJob(NJobSystem::EJobClass(2), 0, 0), mStarted(false) {}
  ~CGraveyardJob() override {}
  NJobSystem::EJobResult PerformJob() override;

  // The names of these are guesses.
  inline bool IsStarted() const { return __atomic_load_n(&mStarted, __ATOMIC_ACQUIRE); }
  inline void SetStarted() { __atomic_store_n(&mStarted, true, __ATOMIC_RELEASE); }
  [[gnu::always_inline]] inline void SetData(const rstl::rc_ptr< SGraveyardJobData >& data) { mData = data; }

private:
  bool mStarted; // since the game began
  rstl::rc_ptr< SGraveyardJobData > mData;
};
CHECK_SIZEOF(CGraveyardJob, 0x50);

NJobSystem::EJobResult CGraveyardJob::PerformJob() {
  const long start = CStopwatch::Now();
  while (mData->mLock.TryLock()) {
    if (mData->mComponents.empty()) {
      mData->mLock.Unlock();
      return NJobSystem::kJR_Done;
    }
    if (!(CStopwatch::ToSeconds(CStopwatch::Now() - start) < mData->mTimeLimit)) {
      mData->mLock.Unlock();
      break;
    }
    CGameObjectComponent* component = *mData->mComponents.begin();
    mData->mComponents.pop_front();
    mData->mLock.Unlock();
    if (component != nullptr) {
      CGameObjectComponent::DestroyComponent(*component);
    }
  }
  CThread::YieldCurrentThread();
  return NJobSystem::kJR_Again;
}

} // namespace

static constexpr float kGraveyardTimeLimit = 0.003f;

static NScriptMsg::EScriptAction skDelete = {'XDEL'};
static NScriptMsg::EScriptEvent skNoEvent = {0};
static rstl::blocked_queue_padding_data skGraveyardPadding = {0, 1, 0};

static inline rstl::rc_ptr< SGraveyardJobData > MakeGraveyardJobData() {
  typedef rstl::rc_ptr_private::rc_ptr_emplace_control_block< SGraveyardJobData > TBlock;
  TBlock* block = NEW TBlock(1, kGraveyardTimeLimit);
  return rstl::rc_ptr< SGraveyardJobData >(block->get_object(), block);
}

CStateManagerObject::CStateManagerObject()
: mByEditorId(TEditorIdAllocator(mByEditorIdMemory))
, mGraveyardMode(kGM_InJob)
, mGraveyardJob(rstl::make_strong< CGraveyardJob, CGraveyardJob >())
, mGraveyardJobData(MakeGraveyardJobData())
, mObjects(NGameObjectList::kQ_Fixed)
, mScriptMsgs(kMaxPumpedMsgs, CScriptMsgQueue::kPMOT_No)
, x4e0108_(false)
, mPumpsPerShrink(60)
, mFirstPump(0)
, mPumps(0) {
  mLoadtimeCallbacks.reserve(64);
  mLoadingFinishedCallbacks.reserve(1);
  mUnloadtimeCallbacks.reserve(64);
  static_cast< CGraveyardJob& >(*mGraveyardJob).SetData(mGraveyardJobData);
}

CStateManagerObject::~CStateManagerObject() {}

CGameObjectComponent* CStateManagerObject::ComponentById(TUniqueId id) { return mObjects.ObjectById(id); }

CGameObjectComponent* CStateManagerObject::GetComponentById(TUniqueId id) const {
  return const_cast< CGameObjectComponent* >(mObjects.GetObjectById(id));
}

CGameObjectComponent* CStateManagerObject::ComponentByIdEvenIfInLimbo(TUniqueId id) {
  return mObjects.ObjectByIdEvenIfInLimbo(id);
}

CGameObjectComponent* CStateManagerObject::GetComponentByIdEvenIfInLimbo(TUniqueId id) const {
  return const_cast< CGameObjectComponent* >(mObjects.GetObjectByIdEvenIfInLimbo(id));
}

void CStateManagerObject::DeleteEntityRequest(const CGameObjectComponent& component) {
  const TUniqueId id =
      CEntityGOC::CastToConstPtr(component) != nullptr ? component.GetUniqueId() : component.GetEntityUniqueId();
  QueueDirectScriptMsg(CScriptMsg::Create(skDelete, kInvalidUniqueId, id,
                                          rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent));
}

void CStateManagerObject::DeleteComponentRequest(TUniqueId id) {
  QueueDirectScriptMsg(CScriptMsg::Create(skDelete, kInvalidUniqueId, id,
                                          rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent));
}

void CStateManagerObject::DeleteChildComponentRequest(const CEntityGOC& entity, TUniqueId id) {
  QueueDirectScriptMsg(CScriptMsg::Create(skDelete, entity.GetUniqueId(), id,
                                          rstl::rc_ptr< const SLdrActionPayload >(), skNoEvent));
}

void CStateManagerObject::ClearGraveyard() {
  while (!mGraveyard.empty()) {
    UpdateGraveyard();
  }
}

void CStateManagerObject::UpdateGraveyard() {
  const long start = CStopwatch::Now();
  if (mGraveyardMode != kGM_InJob) {
    while (!mGraveyard.empty() && CStopwatch::ToSeconds(CStopwatch::Now() - start) < kGraveyardTimeLimit) {
      CGameObjectComponent* component = *mGraveyard.begin();
      mGraveyard.pop_front();
      if (component != nullptr) {
        RemoveComponent(*component);
        CGameObjectComponent::DestroyComponent(*component);
      }
    }
  } else {
    CGraveyardJob& job = static_cast< CGraveyardJob& >(*mGraveyardJob);
    const int count = mGraveyard.size();
    while (!mGraveyard.empty()) {
      CGameObjectComponent* component = *mGraveyard.begin();
      mGraveyard.pop_front();
      if (component != nullptr) {
        RemoveComponent(*component);
        mGraveyardJobData->mLock.Lock();
        mGraveyardJobData->mComponents.push_back(component);
        mGraveyardJobData->mLock.Unlock();
      }
      if (CStopwatch::ToSeconds(CStopwatch::Now() - start) >= kGraveyardTimeLimit) {
        break;
      }
    }
    if (count > 0 && (!job.IsStarted() || job.IsComplete())) {
      job.SetStarted();
      NJobSystem::default_priority_manager().ResetAndEnqueue(*mGraveyardJob);
    }
  }
  if (mGraveyardMode == kGM_InJob && mGraveyardJob->IsComplete()) {
    mGraveyardJobData->mLock.Lock();
    mGraveyardJobData->mComponents.shrink_by_block(skGraveyardPadding);
    mGraveyardJobData->mLock.Unlock();
  }
  if (mGraveyard.empty()) {
    mGraveyard.shrink_by_block(skGraveyardPadding);
  }
}

bool CStateManagerObject::IsGraveyardEmpty() const { return mGraveyard.empty(); }

bool CStateManagerObject::IsGraveyardJobComplete() const {
  if (mGraveyardMode != kGM_InJob) {
    return mGraveyard.empty();
  }
  const CGraveyardJob& job = static_cast< const CGraveyardJob& >(*mGraveyardJob);
  return !job.IsStarted() || job.IsComplete();
}

CSpinLock& CStateManagerObject::GraveyardLock() { return mGraveyardJobData->mLock; }

void CStateManagerObject::RemoveComponent(CGameObjectComponent& component) {
  const TUniqueId id = component.GetUniqueId();
  const CGuid& editorId = component.GetInstanceData().mEditorId;
  if (editorId != kInvalidEditorId) {
    TEditorIdMap::iterator it = mByEditorId.lower_bound(editorId);
    const TEditorIdMap::iterator end = mByEditorId.upper_bound(editorId);
    while (it != end) {
      const TEditorIdMap::iterator at = it;
      ++it;
      if (at->second == id) {
        mByEditorId.erase(at);
        break;
      }
    }
  }
  mObjects.RemoveObject(component);
  mIds.DeallocateValueVersionId(id);
}

TUniqueId CStateManagerObject::AllocateUniqueId() { return mIds.AllocateValueVersionId(); }

void CStateManagerObject::DeallocateUniqueId(TUniqueId id) { mIds.DeallocateValueVersionId(id); }

void CStateManagerObject::AddGlobalEntity(CStateManager& mgr, CEntityGOC& entity) {
  const rstl::ncrc_ptr< CGameArea > area =
      mgr.AreaManager()->LoadedAreaByAssetId(NGameArea::GetGlobalAreaAssetId(mgr.GetType()));
  AddEntityInternal(mgr, entity, *area, kEF_LayerActive | kEF_AreaRelative, kInvalidUniqueId,
                    NGeneration::SGenerationInfo());
  area->AddEntity(mgr, entity);
}

void CStateManagerObject::AddAreaEntity(CStateManager& mgr, CGameArea& area, CEntityGOC& entity, TUniqueId id,
                                        EIsAreaRelativeTransform relative) {
  AddEntityInternal(mgr, entity, area, relative == kIART_Yes ? kEF_LayerActive | kEF_AreaRelative : kEF_LayerActive,
                    id, NGeneration::SGenerationInfo());
  area.AddEntity(mgr, entity);
}

inline void CStateManagerObject::AddToLists(CGameObjectComponent& component) {
  const CGuid& editorId = component.GetInstanceData().mEditorId;
  if (editorId != kInvalidEditorId) {
    mByEditorId.insert(rstl::pair< CGuid, TUniqueId >(editorId, component.GetUniqueId()));
  }
  mObjects.AddObject(component, false);
}

void CStateManagerObject::AddEntityInternal(CStateManager& mgr, CEntityGOC& entity, CGameArea& area, uint flags,
                                            TUniqueId id, const NGeneration::SGenerationInfo& generation) {
  if (entity.GetLoadState() == CGameObjectComponent::kLS_InGraveyard) {
    return;
  }
  AddToLists(entity);
  typedef CGameObjectComponent::SCreateInfo SCreateInfo;
  const SCreateInfo info(entity.GetUniqueId(), id, generation, area,
                         SCreateInfo::EIsGeneratedObject((flags & kEF_Generated) != 0),
                         SCreateInfo::EIsLayerActive((flags & kEF_LayerActive) != 0),
                         SCreateInfo::EIsAreaRelativeTransform((flags & kEF_AreaRelative) != 0));
  entity.SetLoadState(CGameObjectComponent::kLS_Created);
  entity.Create(mgr, info);
}

void CStateManagerObject::RegisterAreaEntity(CStateManager& mgr, CEntityGOC& entity, CGameArea& area,
                                             const CScriptLayer* layer) {
  const uint flags =
      layer == nullptr || layer->IsActive() ? kEF_LayerActive | kEF_AreaRelative : uint(kEF_AreaRelative);
  static const TUniqueId skInvalidId = kInvalidUniqueId;
  AddEntityInternal(mgr, entity, area, flags, skInvalidId, NGeneration::SGenerationInfo());
}

void CStateManagerObject::RegisterGeneratedEntity(CStateManager& mgr, CEntityGOC& entity, CGameArea& area,
                                                  const CScriptLayer* layer, TUniqueId id,
                                                  const NGeneration::SGenerationInfo& generation, bool generated) {
  uint flags = generated ? kEF_AreaRelative | kEF_Generated : kEF_AreaRelative;
  if (layer == nullptr || layer->IsActive()) {
    flags |= kEF_LayerActive;
  }
  AddEntityInternal(mgr, entity, area, flags, id, generation);
}

void CStateManagerObject::RegisterComponent(CGameObjectComponent& component) {
  if (component.GetLoadState() != CGameObjectComponent::kLS_InGraveyard) {
    AddToLists(component);
  }
}

bool CStateManagerObject::AddComponentInternal(CGameObjectComponent& component) {
  if (component.GetLoadState() == CGameObjectComponent::kLS_InGraveyard) {
    return false;
  }
  AddToLists(component);
  return true;
}

// All of them go each step together, so that they can find each other in the next.
void CStateManagerObject::TransferEntitiesFromBirthCanal(CStateManager& mgr,
                                                         const rstl::memory_array< const TUniqueId >& ids) {
  for (TUniqueId id : ids) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(mObjects.ObjectByIdEvenIfInLimbo(id))) {
      entity->SetSelfAndComponentsInEntityLoaded(mgr.ObjectManager());
    }
  }
  const CGameObjectComponent::SEntityLoadedInfo info;
  for (TUniqueId id : ids) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(mObjects.ObjectByIdEvenIfInLimbo(id))) {
      entity->EntityLoaded(mgr, info);
    }
  }
  for (TUniqueId id : ids) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(mObjects.ObjectByIdEvenIfInLimbo(id))) {
      for (TUniqueId componentId : entity->GetComponentIds()) {
        if (CGameObjectComponent* component = mObjects.ObjectById(componentId)) {
          component->ConnectAreaFunctors(mgr);
        }
      }
      entity->ConnectAreaFunctors(mgr);
    }
  }
  for (TUniqueId id : ids) {
    if (CEntityGOC* entity = CEntityGOC::CastToPtr(mObjects.ObjectById(id))) {
      entity->AreaEntitiesLoaded(mgr);
    }
  }
}

void CStateManagerObject::TransferComponentFromBirthCanal(CStateManager& mgr, CGameObjectComponent& component) {
  component.SetLoadState(CGameObjectComponent::kLS_EntityLoaded);
  component.EntityLoaded(mgr, CGameObjectComponent::SEntityLoadedInfo());
  component.ConnectAreaFunctors(mgr);
  if (component.EntityGOC()->GetLoadState() == CGameObjectComponent::kLS_AreaLoaded) {
    component.AreaEntitiesLoaded(mgr);
  }
}

TUniqueId CStateManagerObject::IncrementUniqueIdVersion(CGameObjectComponent& component) {
  const TUniqueId old = component.GetUniqueId();
  const TUniqueId id = mIds.IncrementUniqueIdVersion(old);
  const CGuid& editorId = component.GetInstanceData().mEditorId;
  if (editorId != kInvalidEditorId) {
    TEditorIdMap::iterator it = mByEditorId.lower_bound(editorId);
    const TEditorIdMap::iterator end = mByEditorId.upper_bound(editorId);
    for (; it != end; ++it) {
      if (it->second == old) {
        it->second = id;
        break;
      }
    }
  }
  return id;
}

CUniqueIdEnumerator::TRange CStateManagerObject::GetUniqueIdListForEditorId(CGuid editorId) const {
  if (editorId == CGuid::skInvalidGuidBase) {
    return CUniqueIdEnumerator::TRange(mByEditorId.end(), mByEditorId.end());
  }
  return CUniqueIdEnumerator::TRange(mByEditorId.lower_bound(editorId), mByEditorId.upper_bound(editorId));
}

CUniqueIdEnumerator CStateManagerObject::GetUniqueIdListForConnection(const SConnectionTarget& target) const {
  if (target.mUniqueId == kInvalidUniqueId) {
    return CUniqueIdEnumerator(target.mUniqueId, GetUniqueIdListForEditorId(target.mEditorId));
  }
  return CUniqueIdEnumerator(target.mUniqueId, CUniqueIdEnumerator::TRange(mByEditorId.end(), mByEditorId.end()));
}

TUniqueId CStateManagerObject::GetUniqueIdForEditorId(CGuid editorId) const {
  const TEditorIdMap::const_iterator it = mByEditorId.find(editorId);
  return it != mByEditorId.end() ? it->second : kInvalidUniqueId;
}

TUniqueId CStateManagerObject::GetUniqueIdForConnection(const SConnectionTarget& target) const {
  return target.mUniqueId == kInvalidUniqueId ? GetUniqueIdForEditorId(target.mEditorId) : target.mUniqueId;
}

CGuid CStateManagerObject::GetEditorIdForUniqueId(TUniqueId id) const {
  const CGameObjectComponent* component = mObjects.GetObjectById(id);
  return component != nullptr ? component->GetInstanceData().mEditorId : kInvalidEditorId;
}

const TGameObjectSmallLists&
CStateManagerObject::GetGameObjectSmallList(NGameObjectList::EGameObjectSmallList list) const {
  return mSmallLists[list];
}

TGameObjectSmallLists& CStateManagerObject::GameObjectSmallList(NGameObjectList::EGameObjectSmallList list) {
  return mSmallLists[list];
}

const TGameObjectSmallLists& CStateManagerObject::GetGameObjectSmallListByIndex(uint list) const {
  return mSmallLists[list];
}

TGameObjectSmallLists& CStateManagerObject::GameObjectSmallListByIndex(uint list) { return mSmallLists[list]; }

void CStateManagerObject::AddGameObjectSmallLists(const TGameObjectSmallLists& lists) {
  if (mSmallLists.empty()) {
    mSmallLists.resize(ulong(lists.size()));
    for (TGameObjectSmallLists& kind : mSmallLists) {
      kind.reserve(32);
    }
  }
  for (int i = 0; i < lists.size(); ++i) {
    mSmallLists[i].push_back(lists[i]);
  }
}

void CStateManagerObject::RemoveGameObjectSmallLists(const TGameObjectSmallLists& lists) {
  for (int i = 0; i < lists.size(); ++i) {
    TGameObjectSmallLists& kind = mSmallLists[i];
    for (rstl::ncrc_ptr< IGameObjectSmallList >& list : kind) {
      if (list.get() == lists[i].get()) {
        if (list.get() != kind.back().get()) {
          list = rstl::move(kind.back());
        }
        kind.pop_back();
        break;
      }
    }
  }
}

void CStateManagerObject::MoveComponentToGraveYard(CGameObjectComponent* component) {
  mGraveyard.push_back(component);
  component->SetLoadState(CGameObjectComponent::kLS_InGraveyard);
}

void CStateManagerObject::PumpScriptMsgs(CStateManager& mgr) {
  mScriptMsgs.PumpScriptMsgs(mgr, CScriptMsgQueue::kFAMP_No);
  if (mPumps != mPumpsPerShrink) {
    ++mPumps;
  }
  if (mPumps == mPumpsPerShrink) {
    mPumps = mFirstPump;
    mScriptMsgs.Shrink();
  }
}

void CStateManagerObject::QueueDirectScriptMsg(const CScriptMsg& msg) { mScriptMsgs.QueueScriptMsg(msg); }

int CStateManagerObject::GetScriptMsgCount() const { return mScriptMsgs.GetCount(); }

int CStateManagerObject::GetMaxPumpedMsgs() const { return kMaxPumpedMsgs; }

void CStateManagerObject::ConnectDirectOneTimePumpScriptMsgsCallback(
    const TFunctorR< void, CStateManager& >& callback) {
  mScriptMsgs.ConnectOneTimePumpScriptMsgsCallback(callback);
}

static inline void AddOnce(rstl::deque< CStateManagerObject::TProcessFunctor >& callbacks,
                           const CStateManagerObject::TProcessFunctor& callback) {
  if (rstl::find(callbacks.begin(), callbacks.end(), callback) == callbacks.end()) {
    callbacks.reserve(ulong(long(callbacks.size() + 1)));
    callbacks.push_back(callback);
  }
}

// Whether there are more to come. One that isn't done yet waits for its next turn at the end.
static inline bool CallNext(rstl::deque< CStateManagerObject::TProcessFunctor >& callbacks, CStateManager& mgr,
                            float dt) {
  if (callbacks.empty()) {
    return false;
  }
  const CStateManagerObject::TProcessFunctor callback(callbacks.front());
  callbacks.pop_front();
  if (!callback(mgr, dt)) {
    callbacks.push_back(callback);
  }
  return !callbacks.empty();
}

void CStateManagerObject::AddLoadtimeProcessingCallback(const TProcessFunctor& callback) {
  AddOnce(mLoadtimeCallbacks, callback);
}

bool CStateManagerObject::UpdateLoadtimeProcessQueue(CStateManager& mgr, float dt) {
  return CallNext(mLoadtimeCallbacks, mgr, dt);
}

void CStateManagerObject::AddLoadingFinishedCallback(const TFunctorR< void, CStateManager& >& callback) {
  mLoadingFinishedCallbacks.push_back(callback);
}

void CStateManagerObject::LoadingFinished(CStateManager& mgr) {
  if (!mLoadingFinishedCallbacks.empty()) {
    for (const TFunctorR< void, CStateManager& >& callback : mLoadingFinishedCallbacks) {
      callback(mgr);
    }
    mLoadingFinishedCallbacks.clear();
  }
}

void CStateManagerObject::AddUnloadtimeProcessingCallback(const TProcessFunctor& callback) {
  AddOnce(mUnloadtimeCallbacks, callback);
}

bool CStateManagerObject::UpdateUnloadtimeProcessQueue(CStateManager& mgr, float dt) {
  return CallNext(mUnloadtimeCallbacks, mgr, dt);
}
