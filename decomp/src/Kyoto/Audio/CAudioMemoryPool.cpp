#include "Kyoto/Audio/CAudioMemoryPool.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioMapped.hpp"
#include "Kyoto/Audio/CAxalSystem.hpp"
#include "rstl/construct.hpp"

static const size_t kPageSize = 0x1000;

inline void CAudioMemoryPool::Acquire(void* memory, size_t len) {
  CMutex& mutex = CAudioManager::mpAxalSystem->ConfigMutex();
  mutex.Lock();
  const ulong begin = (reinterpret_cast< ulong >(memory) + kPageSize - 1) & ~(kPageSize - 1);
  const ulong end = reinterpret_cast< ulong >(memory) + len;
  nn::audio::AcquireMemoryPool(CAudioManager::mpAxalSystem->GetRendererConfig(), &mPool, reinterpret_cast< void* >(begin),
                               (end - begin) & ~(kPageSize - 1));
  nn::audio::RequestAttachMemoryPool(&mPool);
  mMemory = nn::audio::GetMemoryPoolAddress(&mPool);
  mSize = nn::audio::GetMemoryPoolSize(&mPool);
  mutex.Unlock();
}

CAudioMemoryPool::CAudioMemoryPool(void* memory, size_t len) : mMemory(nullptr), mSize(0), mPool() {
  Acquire(memory, len);
}

void CAudioMemoryPool::Init(void* memory, size_t len) {
  if (mMemory == nullptr) {
    Acquire(memory, len);
  }
}

CAudioMemoryPool::~CAudioMemoryPool() { Shutdown(); }

void CAudioMemoryPool::Shutdown() {
  if (mMemory == nullptr) {
    return;
  }
  nn::audio::MemoryPoolState state = nn::audio::GetMemoryPoolState(&mPool);
  if (state == nn::audio::MemoryPoolState_RequestAttach || state == nn::audio::MemoryPoolState_Attached) {
    nn::audio::RequestDetachMemoryPool(&mPool);
    nn::audio::RequestUpdateAudioRenderer(CAudioManager::mpAxalSystem->GetRendererHandle(),
                                          CAudioManager::mpAxalSystem->GetRendererConfig());
    state = nn::audio::GetMemoryPoolState(&mPool);
  }
  while (state != nn::audio::MemoryPoolState_Detached) {
    CAudioManager::mpAxalSystem->WaitForAudioFrame();
    nn::audio::RequestUpdateAudioRenderer(CAudioManager::mpAxalSystem->GetRendererHandle(),
                                          CAudioManager::mpAxalSystem->GetRendererConfig());
    state = nn::audio::GetMemoryPoolState(&mPool);
  }
  nn::audio::ReleaseMemoryPool(CAudioManager::mpAxalSystem->GetRendererConfig(), &mPool);
  mMemory = nullptr;
}

size_t CAudioMemoryPool::CalcMinSize(size_t len, size_t align) {
  return ((len + kPageSize - 1) | (kPageSize - 1)) + (align > kPageSize ? align : kPageSize);
}

size_t CAudioMemoryPool::GetAlignment() { return kPageSize; }

size_t CAudioMemoryPool::GetGranularity() { return kPageSize; }

size_t CAudioMemoryPool::GetMemorySize() const { return mSize; }

const void* CAudioMemoryPool::GetMemoryBegin() const { return mMemory; }

const void* CAudioMemoryPool::GetMemoryEnd() const { return static_cast< const uchar* >(mMemory) + mSize; }

void* CAudioMemoryPool::Memory() { return mMemory; }

size_t CAudioMemoryPool::SizeOfMapped() const { return sizeof(CAudioMapped); }

IAllocator::IMapped* CAudioMemoryPool::InitMapped(void* mapped, void* memory, size_t len) {
  const uint offset = static_cast< uchar* >(memory) - static_cast< uchar* >(mMemory);
  return ::new (mapped) CAudioMapped(len, offset, mPool);
}

void* CAudioMemoryPool::Write(size_t offset, const void* data, size_t len) {
  void* to = static_cast< uchar* >(mMemory) + offset;
  nn::audio::CopyMemoryPoolData(&mPool, to, data, len);
  return to;
}

bool CAudioMemoryPool::HasAttachBeenRequested() const { return nn::audio::IsMemoryPoolAttached(&mPool); }

bool CAudioMemoryPool::IsRequestingAttach() const {
  return nn::audio::GetMemoryPoolState(&mPool) == nn::audio::MemoryPoolState_RequestAttach;
}

bool CAudioMemoryPool::IsAttached() const {
  return nn::audio::GetMemoryPoolState(&mPool) == nn::audio::MemoryPoolState_Attached;
}

bool CAudioMemoryPool::IsRequestingDetach() const {
  return nn::audio::GetMemoryPoolState(&mPool) == nn::audio::MemoryPoolState_RequestDetach;
}

bool CAudioMemoryPool::IsDetached() const {
  return nn::audio::GetMemoryPoolState(&mPool) == nn::audio::MemoryPoolState_Detached;
}
