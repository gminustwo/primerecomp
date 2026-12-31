#include "Kyoto/Alloc/CGameAllocatorStack.hpp"

#include "Kyoto/Alloc/CMemorySys.hpp"

const CGameAllocatorStack::CDebugFlags CGameAllocatorStack::skDefaultDebugFlags(0xd);

static inline CGameAllocatorStack::CDebugFlags GetFlags(CGameAllocatorStack::CDebugFlags flags) {
  switch (CMemorySys::GetDebugLayers()) {
  case CMemorySys::kDL_None:
    return CGameAllocatorStack::CDebugFlags();
  case CMemorySys::kDL_Some:
    return CGameAllocatorStack::skDefaultDebugFlags;
  case CMemorySys::kDL_All:
    return CGameAllocatorStack::CDebugFlags(-1);
  default:
    return flags;
  }
}

static inline size_t GetAudioStackSize(size_t len) {
  const size_t size = size_t(float(long(len)) * 0.1f);
  const size_t most = 0xa00000;
  return size < most ? size : most;
}

CGameAllocatorStack::CGameAllocatorStack(void* memory, size_t len, CDebugFlags flags)
: mDebugFlags(GetFlags(flags))
, mAudio(memory, len, GetAudioStackSize(len))
, mGraphics(mAudio.Memory(), mAudio.GetMemorySize(), IMappedMemory::EType(kMT_Graphics | kMT_Packed),
            CAllocatorLayerMappedGraphicsFrame::kTDI_Yes)
, mStack(mGraphics.Memory(), mGraphics.GetMemorySize()) {
  CAllocatorLayer* graphics = &mGraphics;
  CAllocatorLayer* audio = &mAudio;
  mAllocator = audio->Link(graphics->Link(&mStack, CAllocatorLayer::kLOLA_No),
                           CAllocatorLayer::kLOLA_No);
  mMemory = memory;
  mSize = len;
}

CGameAllocatorStack::~CGameAllocatorStack() {
  IAllocator* allocator = mAllocator;
  for (int i = 0; i < 2; ++i) {
    CAllocatorLayer* layer = static_cast< CAllocatorLayer* >(allocator);
    allocator = layer->GetLinked();
    layer->Link(nullptr, CAllocatorLayer::kLOLA_No);
  }
  mAllocator = allocator;
}

void* CGameAllocatorStack::Alloc(size_t len, size_t align, EHint hint, EScope scope,
                                 SDebugInfo* info) {
  return mAllocator->Alloc(len, align, hint, scope, info);
}

bool CGameAllocatorStack::Free(void* ptr) { return mAllocator->Free(ptr); }

bool CGameAllocatorStack::Contains(const void* ptr) const { return mAllocator->Contains(ptr); }

size_t CGameAllocatorStack::GetSize(const void* ptr) const { return mAllocator->GetSize(ptr); }

IAllocator::SDebugInfo CGameAllocatorStack::GetDebugInfo(const void* ptr) const {
  return mAllocator->GetDebugInfo(ptr);
}

void* CGameAllocatorStack::Resize(const void* ptr, size_t len, EPosition position) {
  return mAllocator->Resize(ptr, len, position);
}

bool CGameAllocatorStack::ReleaseAll() { return mAllocator->ReleaseAll(); }

bool CGameAllocatorStack::QueryInterface(EInterfaceId id, void** out) {
  return mAllocator->QueryInterface(id, out);
}

void CGameAllocatorStack::Think(float dt) { mAllocator->Think(dt); }
