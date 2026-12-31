#include "Kyoto/Alloc/CAllocatorList.hpp"

#include "Kyoto/Alloc/SAllocatorCallbacks.hpp"
#include "Kyoto/Basics/CBasics.hpp"

SAllocatorNode::SAllocatorNode(IAllocator* allocator)
: mPrev(nullptr), mNext(nullptr), mAllocator(allocator) {}

CAllocatorList::CAllocatorList(const char* name)
: mName(name != nullptr ? name : "CAllocatorList"), mHead(nullptr), mTail(nullptr), mCount(0) {}

CAllocatorList::~CAllocatorList() {
  SAllocatorNode* node = mHead;
  while (node != nullptr) {
    SAllocatorNode* next = node->mNext;
    Unlink(*node);
    node = next;
  }
}

void CAllocatorList::PushBack(SAllocatorNode& node) {
  SAllocatorNode* tail = mTail;
  node.mPrev = tail;
  if (tail != nullptr) {
    tail->mNext = &node;
  }
  node.mNext = nullptr;
  ++mCount;
  if (mHead == nullptr) {
    mHead = &node;
  }
  if (mTail == tail) {
    mTail = &node;
  }
}

SAllocatorNode* CAllocatorList::PopFront() {
  SAllocatorNode* node = mHead;
  if (node != nullptr) {
    Unlink(*node);
  }
  return node;
}

bool CAllocatorList::Remove(SAllocatorNode& node) {
  if (!Contains(node)) {
    return false;
  }
  Unlink(node);
  return true;
}

SAllocatorNode* CAllocatorList::RemoveIf(bool (*predicate)(const IAllocator*, void*),
                                         void* context) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (predicate(node->mAllocator, context)) {
      Unlink(*node);
      return node;
    }
  }
  return nullptr;
}

bool CAllocatorList::Contains(const SAllocatorNode& node) const {
  for (const SAllocatorNode* it = mHead; it != nullptr; it = it->mNext) {
    if (it == &node) {
      return true;
    }
  }
  return false;
}

int CAllocatorList::GetCount() const { return static_cast< int >(mCount); }

bool CAllocatorList::IsEmpty() const { return mHead == nullptr; }

IAllocator* CAllocatorList::GetAllocator(uint index) const {
  for (const SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (index == 0) {
      return node->mAllocator;
    }
    --index;
  }
  return nullptr;
}

bool CAllocatorList::Traverse(bool (*visit)(const IAllocator*, void*), void* context) const {
  for (const SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (!visit(node->mAllocator, context)) {
      return false;
    }
  }
  return true;
}

bool CAllocatorList::RTraverse(bool (*visit)(const IAllocator*, void*), void* context) const {
  for (const SAllocatorNode* node = mTail; node != nullptr; node = node->mPrev) {
    if (!visit(node->mAllocator, context)) {
      return false;
    }
  }
  return true;
}

bool CAllocatorList::Initialize() {
  bool result = true;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    result &= node->mAllocator->Initialize();
  }
  return result;
}

void CAllocatorList::Startup() {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    node->mAllocator->Startup();
  }
}

void CAllocatorList::Shutdown() {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    node->mAllocator->Shutdown();
  }
}

void* CAllocatorList::Alloc(size_t len, size_t align, EHint hint, EScope scope, SDebugInfo* info) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (void* ptr = node->mAllocator->Alloc(len, align, hint, scope, info)) {
      return ptr;
    }
  }
  return nullptr;
}

bool CAllocatorList::Free(void* ptr) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return node->mAllocator->Free(ptr);
    }
  }
  return false;
}

bool CAllocatorList::Contains(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return true;
    }
  }
  return false;
}

size_t CAllocatorList::GetSize(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return node->mAllocator->GetSize(ptr);
    }
  }
  return 0;
}

IAllocator::SDebugInfo CAllocatorList::GetDebugInfo(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return node->mAllocator->GetDebugInfo(ptr);
    }
  }
  return SDebugInfo();
}

void* CAllocatorList::Resize(const void* ptr, size_t len, EPosition position) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return node->mAllocator->Resize(ptr, len, position);
    }
  }
  return nullptr;
}

bool CAllocatorList::ReleaseAll() {
  bool result = true;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    result &= node->mAllocator->ReleaseAll();
  }
  return result;
}

bool CAllocatorList::QueryInterface(EInterfaceId id, void** out) {
  switch (id) {
  case kIID_Context:
    *out = static_cast< IAllocatorContext* >(this);
    return true;
  case kIID_Enumerate:
    *out = static_cast< IAllocatorEnumerate* >(this);
    return true;
  case kIID_Expandable:
    *out = static_cast< IAllocatorExpandable* >(this);
    return true;
  case kIID_HeapMetrics:
    *out = static_cast< IAllocatorHeapMetrics* >(this);
    return true;
  case kIID_MappedMemory:
    *out = static_cast< IAllocatorMappedMemory* >(this);
    return true;
  case kIID_Statistics:
    *out = static_cast< IAllocatorStatistics* >(this);
    return true;
  default:
    return false;
  }
}

void CAllocatorList::Think(float dt) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    node->mAllocator->Think(dt);
  }
}

IMappedMemory* CAllocatorList::AllocMappedMemory(size_t len, size_t align, EHint hint,
                                                 IMappedMemory::EType type, SDebugInfo* info) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* mapped = QueryAllocator< IAllocatorMappedMemory >(node->mAllocator,
                                                                kIID_MappedMemory)) {
      if (IMappedMemory* memory = mapped->AllocMappedMemory(len, align, hint, type, info)) {
        return memory;
      }
    }
  }
  return nullptr;
}

bool CAllocatorList::FreeMappedMemory(IMappedMemory* memory) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* mapped = QueryAllocator< IAllocatorMappedMemory >(node->mAllocator, kIID_MappedMemory);
    if (mapped != nullptr && mapped->ContainsMappedMemory(memory)) {
      return mapped->FreeMappedMemory(memory);
    }
  }
  return false;
}

bool CAllocatorList::ContainsMappedMemory(const IMappedMemory* memory) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* mapped = QueryAllocator< IAllocatorMappedMemory >(node->mAllocator, kIID_MappedMemory);
    if (mapped != nullptr && mapped->ContainsMappedMemory(memory)) {
      return true;
    }
  }
  return false;
}

IAllocator::SDebugInfo
CAllocatorList::GetDebugInfoMappedMemory(const IMappedMemory* memory) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* mapped = QueryAllocator< IAllocatorMappedMemory >(node->mAllocator, kIID_MappedMemory);
    if (mapped != nullptr && mapped->ContainsMappedMemory(memory)) {
      return mapped->GetDebugInfoMappedMemory(memory);
    }
  }
  return SDebugInfo();
}

bool CAllocatorList::Expand(void* ptr, size_t len) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* expandable = QueryAllocator< IAllocatorExpandable >(node->mAllocator, kIID_Expandable);
    if (expandable != nullptr && expandable->Expand(ptr, len)) {
      return true;
    }
  }
  return false;
}

void* CAllocatorList::Contract(size_t* len) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* expandable =
            QueryAllocator< IAllocatorExpandable >(node->mAllocator, kIID_Expandable)) {
      if (void* ptr = expandable->Contract(len)) {
        return ptr;
      }
    }
  }
  return nullptr;
}

bool CAllocatorList::HasExpansions() const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* expandable = QueryAllocator< IAllocatorExpandable >(node->mAllocator, kIID_Expandable);
    if (expandable != nullptr && expandable->HasExpansions()) {
      return true;
    }
  }
  return false;
}

int CAllocatorList::GetNumHeaps() const { return static_cast< int >(mCount); }

char* CAllocatorList::GetHeapName(int heap, void* buf, size_t len) const {
  char* text = static_cast< char* >(buf);
  if (heap < 0) {
    CBasics::StringizeToBuffer(text, static_cast< uint >(len), "%s", "Invalid");
  } else if (static_cast< uint >(heap) >= mCount) {
    CBasics::StringizeToBuffer(text, static_cast< uint >(len), "%s", mName);
  } else {
    if (auto* metrics = QueryAllocator< IAllocatorHeapMetrics >(
            GetAllocator(static_cast< uint >(heap)), kIID_HeapMetrics)) {
      return metrics->GetHeapName(IAllocatorHeapMetrics::kAllHeaps, buf, len);
    }
    CBasics::StringizeToBuffer(text, static_cast< uint >(len), "Allocator%02d", heap);
  }
  return text;
}

IAllocatorHeapMetrics::SHeapMetrics
CAllocatorList::GetHeapMetrics(int heap, EHeapMetricsFlags flags) const {
  SHeapMetrics result;
  if (static_cast< size_t >(heap) >= mCount) {
    for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
      if (auto* metrics =
              QueryAllocator< IAllocatorHeapMetrics >(node->mAllocator, kIID_HeapMetrics)) {
        result.Combine(metrics->GetHeapMetrics(IAllocatorHeapMetrics::kAllHeaps, flags));
      }
    }
  } else if (heap >= 0) {
    if (auto* metrics = QueryAllocator< IAllocatorHeapMetrics >(
            GetAllocator(static_cast< uint >(heap)), kIID_HeapMetrics)) {
      result = metrics->GetHeapMetrics(IAllocatorHeapMetrics::kAllHeaps, flags);
    }
  }
  return result;
}

int CAllocatorList::GetHeapIndex(const void* ptr) const {
  int heap = 0;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (node->mAllocator->Contains(ptr)) {
      return heap;
    }
    ++heap;
  }
  return -1;
}

uint CAllocatorList::GetCategoryCount(ECategory category) const {
  uint result = 0;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* context = QueryAllocator< IAllocatorContext >(node->mAllocator, kIID_Context)) {
      result += context->GetCategoryCount(category);
    }
  }
  return result;
}

size_t CAllocatorList::GetCategorySize(ECategory category) const {
  size_t result = 0;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* context = QueryAllocator< IAllocatorContext >(node->mAllocator, kIID_Context)) {
      result += context->GetCategorySize(category);
    }
  }
  return result;
}

uint CAllocatorList::GetHeapCategoryCount(int heap, ECategory category) const {
  auto* context =
      QueryAllocator< IAllocatorContext >(GetAllocator(static_cast< uint >(heap)), kIID_Context);
  return context != nullptr ? context->GetCategoryCount(category) : 0;
}

size_t CAllocatorList::GetHeapCategorySize(int heap, ECategory category) const {
  auto* context =
      QueryAllocator< IAllocatorContext >(GetAllocator(static_cast< uint >(heap)), kIID_Context);
  return context != nullptr ? context->GetCategorySize(category) : 0;
}

void CAllocatorList::SetNoLeak(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* enumerate = QueryAllocator< IAllocatorEnumerate >(node->mAllocator, kIID_Enumerate);
    if (enumerate != nullptr && node->mAllocator->Contains(ptr)) {
      enumerate->SetNoLeak(ptr);
      return;
    }
  }
}

void CAllocatorList::ClrNoLeak(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* enumerate = QueryAllocator< IAllocatorEnumerate >(node->mAllocator, kIID_Enumerate);
    if (enumerate != nullptr && node->mAllocator->Contains(ptr)) {
      enumerate->ClrNoLeak(ptr);
      return;
    }
  }
}

bool CAllocatorList::GetNoLeak(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* enumerate = QueryAllocator< IAllocatorEnumerate >(node->mAllocator, kIID_Enumerate);
    if (enumerate != nullptr && node->mAllocator->Contains(ptr)) {
      return enumerate->GetNoLeak(ptr);
    }
  }
  return true;
}

IAllocatorEnumerate::SAllocInfo CAllocatorList::GetAllocInfo(const void* ptr) const {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    auto* enumerate = QueryAllocator< IAllocatorEnumerate >(node->mAllocator, kIID_Enumerate);
    if (enumerate != nullptr && node->mAllocator->Contains(ptr)) {
      return enumerate->GetAllocInfo(ptr);
    }
  }
  return SAllocInfo();
}

// Only allocators that can enumerate count in the index the callback gets.
int CAllocatorList::EnumAllocations(FEnumCallback callback, const void* context, bool flag) const {
  int result = 0;
  int heap = 0;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* enumerate =
            QueryAllocator< IAllocatorEnumerate >(node->mAllocator, kIID_Enumerate)) {
      const SHeapEnumeration wrapped = {callback, context, heap++};
      result += enumerate->EnumAllocations(SHeapEnumeration::Callback, &wrapped, flag);
    }
  }
  return result;
}

void CAllocatorList::NamedEvent(const char* name) {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* statistics =
            QueryAllocator< IAllocatorStatistics >(node->mAllocator, kIID_Statistics)) {
      statistics->NamedEvent(name);
    }
  }
}

void CAllocatorList::DumpStatistics(FPrintCallback print, const void* context, uint flags) const {
  int heap = 0;
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* statistics =
            QueryAllocator< IAllocatorStatistics >(node->mAllocator, kIID_Statistics)) {
      const SHeapPrint wrapped = {print, context, heap++};
      statistics->DumpStatistics(SHeapPrint::Callback, &wrapped, flags);
    }
  }
}

void CAllocatorList::FlushLogs() {
  for (SAllocatorNode* node = mHead; node != nullptr; node = node->mNext) {
    if (auto* statistics =
            QueryAllocator< IAllocatorStatistics >(node->mAllocator, kIID_Statistics)) {
      statistics->FlushLogs();
    }
  }
}
