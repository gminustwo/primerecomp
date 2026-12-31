#include "Kyoto/Audio/CAllocatorLayerMappedAudioStacks.hpp"

#include "rstl/construct.hpp"

CAllocatorLayerMappedAudioStacks::CAllocatorLayerMappedAudioStacks(void* memory, size_t len, size_t stackSize)
: mStackSize(stackSize), mMemory(memory), mSize(len) {}

CAllocatorLayerMappedAudioStacks::~CAllocatorLayerMappedAudioStacks() {}

size_t CAllocatorLayerMappedAudioStacks::GetAlignment() { return CAudioMemoryPool::GetAlignment(); }

size_t CAllocatorLayerMappedAudioStacks::GetGranularity() { return CAudioMemoryPool::GetGranularity(); }

void* CAllocatorLayerMappedAudioStacks::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  if (void* memory = mAllocator->Alloc(len, align, hint, scope, info)) {
    return memory;
  }
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (void* memory = stack->Alloc(len, align, hint, scope, info)) {
      return memory;
    }
  }
  return nullptr;
}

bool CAllocatorLayerMappedAudioStacks::Free(void* ptr) {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->Free(ptr);
    }
  }
  return mAllocator->Free(ptr);
}

size_t CAllocatorLayerMappedAudioStacks::GetSize(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->GetSize(ptr);
    }
  }
  return mAllocator->GetSize(ptr);
}

IAllocator::SDebugInfo CAllocatorLayerMappedAudioStacks::GetDebugInfo(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->GetDebugInfo(ptr);
    }
  }
  return mAllocator->GetDebugInfo(ptr);
}

void* CAllocatorLayerMappedAudioStacks::Resize(const void* ptr, size_t len, EPosition position) {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->Resize(ptr, len, position);
    }
  }
  return mAllocator->Resize(ptr, len, position);
}

bool CAllocatorLayerMappedAudioStacks::ReleaseAll() {
  bool released = false;
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    released |= stack->ReleaseAll();
  }
  while (Contract()) {
  }
  released |= mAllocator->ReleaseAll();
  return released;
}

bool CAllocatorLayerMappedAudioStacks::Contract() {
  SAudioStack* stack = mStacks.first();
  if (stack == nullptr || stack->HasAllocations()) {
    return false;
  }
  mStacks.remove(*mStacks.first());
  void* memory = stack->GetMemory();
  stack->~SAudioStack();
  mAllocator->Free(memory);
  return true;
}

bool CAllocatorLayerMappedAudioStacks::QueryInterface(EInterfaceId id, void** out) {
  if (id == kIID_Enumerate) {
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  }
  if (id == kIID_MappedMemory) {
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  }
  return mAllocator->QueryInterface(id, out);
}

void CAllocatorLayerMappedAudioStacks::Think(float dt) {
  while (Contract()) {
  }
  mAllocator->Think(dt);
}

IMappedMemory* CAllocatorLayerMappedAudioStacks::AllocMappedMemory(size_t len, size_t align, EHint hint,
                                                                   IMappedMemory::EType type, SDebugInfo* info) {
  if (type == IMappedMemory::kMT_Audio) {
    for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
      if (IMappedMemory* memory = stack->AllocMappedMemory(len, align, hint, type, info)) {
        return memory;
      }
    }
    if (SAudioStack* stack = Expand(len, align, hint)) {
      return stack->AllocMappedMemory(len, align, hint, type, info);
    }
    return nullptr;
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->AllocMappedMemory(len, align, hint, type, info);
  }
  return nullptr;
}

// The stack's object is behind its memory, in the same block.
CAllocatorLayerMappedAudioStacks::SAudioStack* CAllocatorLayerMappedAudioStacks::Expand(size_t len, size_t align,
                                                                                        EHint hint) {
  CAllocatorMappedAudioStackHelper helper;
  helper.Alloc(len, align, hint, IMappedMemory::kMT_Audio);
  size_t size = helper.CalcHeapSize(1, 1);
  if (size < mStackSize) {
    size = mStackSize;
  }
  void* memory =
      mAllocator->Alloc(size + sizeof(SAudioStack) + alignof(SAudioStack) - 1, 1, hint, EScope(-1), nullptr);
  if (memory == nullptr) {
    return nullptr;
  }
  uchar* object = reinterpret_cast< uchar* >(
      (reinterpret_cast< ulong >(memory) + size + alignof(SAudioStack) - 1) & ~(alignof(SAudioStack) - 1));
  SAudioStack* stack = ::new (object) SAudioStack(memory, object - static_cast< uchar* >(memory));
  mStacks.push_back(*stack);
  return stack;
}

bool CAllocatorLayerMappedAudioStacks::FreeMappedMemory(IMappedMemory* memory) {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->ContainsMappedMemory(memory)) {
      return stack->FreeMappedMemory(memory);
    }
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->FreeMappedMemory(memory);
  }
  return false;
}

bool CAllocatorLayerMappedAudioStacks::ContainsMappedMemory(const IMappedMemory* memory) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->ContainsMappedMemory(memory)) {
      return true;
    }
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->ContainsMappedMemory(memory);
  }
  return false;
}

IAllocator::SDebugInfo CAllocatorLayerMappedAudioStacks::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->ContainsMappedMemory(memory)) {
      return stack->GetDebugInfoMappedMemory(memory);
    }
  }
  IAllocatorMappedMemory* mapped = nullptr;
  if (mAllocator->QueryInterface(kIID_MappedMemory, reinterpret_cast< void** >(&mapped))) {
    return mapped->GetDebugInfoMappedMemory(memory);
  }
  return SDebugInfo();
}

void CAllocatorLayerMappedAudioStacks::SetNoLeak(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      stack->SetNoLeak(ptr);
      return;
    }
  }
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    enumerate->SetNoLeak(ptr);
  }
}

void CAllocatorLayerMappedAudioStacks::ClrNoLeak(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      stack->ClrNoLeak(ptr);
      return;
    }
  }
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    enumerate->ClrNoLeak(ptr);
  }
}

bool CAllocatorLayerMappedAudioStacks::GetNoLeak(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->GetNoLeak(ptr);
    }
  }
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    return enumerate->GetNoLeak(ptr);
  }
  return true;
}

IAllocatorEnumerate::SAllocInfo CAllocatorLayerMappedAudioStacks::GetAllocInfo(const void* ptr) const {
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    if (stack->Contains(ptr)) {
      return stack->GetAllocInfo(ptr);
    }
  }
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    return enumerate->GetAllocInfo(ptr);
  }
  return SAllocInfo();
}

int CAllocatorLayerMappedAudioStacks::EnumAllocations(FEnumCallback callback, const void* context, bool flag) const {
  IAllocatorEnumerate* enumerate = nullptr;
  if (mAllocator->QueryInterface(kIID_Enumerate, reinterpret_cast< void** >(&enumerate))) {
    const SEnumContext own = {this, callback, context, flag};
    return enumerate->EnumAllocations(EnumCallbackAudioStack, &own, flag);
  }
  int count = 0;
  for (SAudioStack* stack = mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    count += stack->EnumAllocations(callback, context, flag);
  }
  return count;
}

// In place of a block that is a stack come the stack's own blocks.
bool CAllocatorLayerMappedAudioStacks::EnumCallbackAudioStack(int heap, const SAllocInfo& info, const void* context) {
  const SEnumContext& own = *static_cast< const SEnumContext* >(context);
  const uchar* begin = static_cast< const uchar* >(info.mPtr);
  for (SAudioStack* stack = own.mLayer->mStacks.first(); stack != nullptr; stack = Stacks::next(*stack)) {
    const uchar* memory = static_cast< const uchar* >(stack->GetMemory());
    if (begin <= memory && begin + info.mSize > memory) {
      stack->EnumAllocations(own.mCallback, own.mContext, own.x18_);
      return true;
    }
  }
  return own.mCallback(heap, info, own.mContext);
}

CAllocatorLayerMappedAudioStacks::SAudioStack::~SAudioStack() {}
