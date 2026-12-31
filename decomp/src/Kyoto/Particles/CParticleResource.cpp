#include "Kyoto/Particles/CParticleResource.hpp"

#include "Kyoto/Graphics/NParticleGfxMem.hpp"
#include "Kyoto/Particles/CComponentInstance.hpp"
#include "Kyoto/Particles/CElementGen.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/CParticleTransformDataFactory.hpp"
#include "Kyoto/Particles/CParticleTransformDesc.hpp"
#include "Kyoto/Threads/CThread.hpp"

CSpinLock CParticleResource::sUsageLock(32);
CParticleResource* CParticleResource::sParticleObj;

CParticleResource::CParticleResource()
: mRefCount(1)
, mRayCastEvalCollisionFilter(nullptr)
, mDeleteRayCastEvalCollisionFilter(nullptr)
, mUpdateJobsEnabled(true)
, mDuplicateGraveyardEntryDetection(false)
, mUpdateJobsPermanentlyDisabled(false)
, mUpdateJobs(0)
, mGraveyardLock(32) {
  NParticleGfxMem::add_ref();
  CElementGen::Initialize();
  mCustomTransform.reset(NEW TToken< CParticleTransformDesc >(CParticleTransformDataFactory::LoadCustomDesc()));
}

CParticleResource::~CParticleResource() {
  if (mRayCastEvalCollisionFilter != nullptr) {
    mDeleteRayCastEvalCollisionFilter(mRayCastEvalCollisionFilter);
  }
  CElementGen::ShutDown();
  NParticleGfxMem::dec_ref();
}

void CParticleResource::AddRef() {
  alignas(CParticleResource) static char sStorage[sizeof(CParticleResource)];
  sUsageLock.Lock();
  if (sParticleObj == nullptr) {
    sParticleObj = ::new (static_cast< void* >(sStorage)) CParticleResource;
  } else {
    ++sParticleObj->mRefCount;
  }
  sUsageLock.Unlock();
}

void CParticleResource::ReleaseRef() {
  sUsageLock.Lock();
  if (sParticleObj != nullptr && --sParticleObj->mRefCount == 0) {
    CParticleResource* const object = sParticleObj;
    sParticleObj = nullptr;
    object->~CParticleResource();
  }
  sUsageLock.Unlock();
}

CParticleResourceRef::CParticleResourceRef() { CParticleResource::AddRef(); }

CParticleResourceRef::~CParticleResourceRef() { CParticleResource::ReleaseRef(); }

CToken* CParticleResourceRef::GetCustomTransformToken() {
  return CParticleResource::sParticleObj != nullptr ? CParticleResource::sParticleObj->mCustomTransform.get() : nullptr;
}

void* CParticleResourceRef::GetRayCastEvalCollisionFilter() {
  return CParticleResource::sParticleObj->mRayCastEvalCollisionFilter;
}

void CParticleResourceRef::SetRayCastEvalCollisionFilter(void* filter, void (*destroy)(void* filter)) {
  CParticleResource::sParticleObj->mRayCastEvalCollisionFilter = filter;
  CParticleResource::sParticleObj->mDeleteRayCastEvalCollisionFilter = destroy;
}

void CParticleResourceRef::EnableUpdateJobs(bool enable) {
  CParticleResource::sUsageLock.Lock();
  CParticleResource* const object = CParticleResource::sParticleObj;
  object->mUpdateJobsEnabled = enable && !object->mUpdateJobsPermanentlyDisabled;
  CParticleResource::sUsageLock.Unlock();
}

void CParticleResourceRef::EnableDuplicateGraveyardEntryDetection(bool enable) {
  CParticleResource::EnableDuplicateGraveyardEntryDetection(enable);
}

void CParticleResource::EnableDuplicateGraveyardEntryDetection(bool enable) {
  sUsageLock.Lock();
  sParticleObj->mDuplicateGraveyardEntryDetection = enable;
  sUsageLock.Unlock();
}

void CParticleResourceRef::PermanentlyDisableUpdateJobs() { CParticleResource::PermanentlyDisableUpdateJobs(); }

void CParticleResource::PermanentlyDisableUpdateJobs() {
  sUsageLock.Lock();
  sParticleObj->mUpdateJobsPermanentlyDisabled = true;
  sParticleObj->mUpdateJobsEnabled = false;
  sUsageLock.Unlock();
}

bool CParticleResourceRef::PopParticleUpdateJobData(CParticleGenUpdateJobData& data) {
  return CParticleResource::PopParticleUpdateJobData(data);
}

bool CParticleResource::PopParticleUpdateJobData(CParticleGenUpdateJobData& data) {
  sUsageLock.Lock();
  const bool found = !sParticleObj->mUpdateJobData.empty();
  if (found) {
    data = sParticleObj->mUpdateJobData.front();
    sParticleObj->mUpdateJobData.pop_front();
  }
  sUsageLock.Unlock();
  return found;
}

void CParticleResourceRef::QueueParticleUpdateJobData(CParticleGen* gen, double dt,
                                                      const NParticle::TUpdateFlags& flags) {
  CParticleResource::QueueParticleUpdateJobData(gen, dt, flags, CParticleGenUpdateJobData::TDoneCallback());
}

void CParticleResource::QueueParticleUpdateJobData(CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags,
                                                   const CParticleGenUpdateJobData::TDoneCallback& done) {
  if (gen == nullptr) {
    return;
  }
  __atomic_add_fetch(&sParticleObj->mUpdateJobs, 1, __ATOMIC_ACQ_REL);
  sUsageLock.Lock();
  sParticleObj->mUpdateJobData.push_back(CParticleGenUpdateJobData(gen, dt, flags, done));
  sUsageLock.Unlock();
  if (sParticleObj->mUpdateJob.IsIdle()) {
    sParticleObj->mUpdateJob.SetQueued();
    NJobSystem::default_priority_manager().Enqueue(sParticleObj->mUpdateJob);
  }
}

void CParticleResourceRef::QueueParticleUpdateJobData(
    CParticleGen* gen, double dt, const NParticle::TUpdateFlags& flags,
    const TFunctorR< void, const CParticleGenUpdateJobData& >& done) {
  CParticleResource::QueueParticleUpdateJobData(gen, dt, flags, done);
}

void CParticleResourceRef::NotifyParticleUpdateJobFinished() {
  __atomic_sub_fetch(&CParticleResource::sParticleObj->mUpdateJobs, 1, __ATOMIC_ACQ_REL);
}

void CParticleResourceRef::ProcessAllParticleUpdateJobs() { CParticleResource::ProcessAllParticleUpdateJobs(); }

void CParticleResource::ProcessAllParticleUpdateJobs() {
  CParticleGenUpdateJobData data;
  while (PopParticleUpdateJobData(data)) {
    data.GetGen()->Update(data.GetDt(), data.GetFlags());
    __atomic_sub_fetch(&sParticleObj->mUpdateJobs, 1, __ATOMIC_ACQ_REL);
    data.CallDone();
  }
  while (__atomic_load_n(&sParticleObj->mUpdateJobs, __ATOMIC_ACQUIRE) != 0) {
    CThread::YieldCurrentThread();
  }
}

void CParticleResourceRef::UpdateParticleGraveyard() { CParticleResource::UpdateParticleGraveyard(); }

void CParticleResource::UpdateParticleGraveyard() {
  sParticleObj->mGraveyardLock.Lock();
  while (!sParticleObj->mEffectGraveyard.empty()) {
    CParticleGen* const gen = sParticleObj->mEffectGraveyard.back();
    sParticleObj->mEffectGraveyard.pop_back();
    sParticleObj->mGraveyardLock.Unlock();
    delete gen; // it may add others
    sParticleObj->mGraveyardLock.Lock();
  }
  sParticleObj->mEffectGraveyard.clear();
  sParticleObj->mGraveyardLock.Unlock();

  sParticleObj->mGraveyardLock.Lock();
  while (!sParticleObj->mSpawnEventGraveyard.empty()) {
    CComponentInstance* const component = sParticleObj->mSpawnEventGraveyard.back();
    sParticleObj->mSpawnEventGraveyard.pop_back();
    sParticleObj->mGraveyardLock.Unlock();
    delete component;
    sParticleObj->mGraveyardLock.Lock();
  }
  sParticleObj->mSpawnEventGraveyard.clear();
  sParticleObj->mGraveyardLock.Unlock();
}

void CParticleResourceRef::AddParticleEffectToGraveyard(CParticleGen* gen) {
  gen->OnDelete();
  CParticleResource::AddParticleEffectToGraveyard(gen);
}

void CParticleResource::AddParticleEffectToGraveyard(CParticleGen* gen) {
  CSpinLock& lock = sParticleObj->mGraveyardLock;
  lock.Lock();
  AddToGraveyard(sParticleObj->mEffectGraveyard, gen);
  lock.Unlock();
}

void CParticleResourceRef::AddParticleSpawnEventInstanceToGraveyard(CComponentInstance* component) {
  CParticleResource::AddParticleSpawnEventInstanceToGraveyard(component);
}

void CParticleResource::AddParticleSpawnEventInstanceToGraveyard(CComponentInstance* component) {
  CSpinLock& lock = sParticleObj->mGraveyardLock;
  lock.Lock();
  AddToGraveyard(sParticleObj->mSpawnEventGraveyard, component);
  lock.Unlock();
}
