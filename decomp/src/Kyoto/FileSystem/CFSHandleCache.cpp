#include "Kyoto/FileSystem/CFSHandleCache.hpp"

#include "Kyoto/FileSystem/CFSEntry.hpp"

namespace {

struct SSearch {
  explicit SSearch(const ulong& handle) : mFound(nullptr), mHandle(handle) {}

  CFSEntry* mFound;
  ulong mHandle;
};

bool HasHandle(const IFSNode& node, const void* context) {
  CFSEntry& entry = const_cast< CFSEntry& >(static_cast< const CFSEntry& >(node));
  SSearch& search = *static_cast< SSearch* >(const_cast< void* >(context));
  if (search.mHandle == entry.GetHandle()) {
    search.mFound = &entry;
    return true;
  }
  return false;
}

bool IsUnused(const IFSNode& node, const void*) {
  return static_cast< const CFSEntry& >(node).GetRefCount() == 0;
}

inline CFSEntry* Find(CFSCache& cache, const ulong& handle) {
  SSearch search(handle);
  cache.FindIf(HasHandle, &search);
  return search.mFound;
}

} // namespace

CFSHandleCache::CFSHandleCache(FCreate create, FDestroy destroy, ulong maxActive)
: mCreate(create), mDestroy(destroy), mActive(maxActive), mInactive(0x7fffffff) {}

CFSHandleCache::~CFSHandleCache() {}

bool CFSHandleCache::AddRef(const ulong& handle, const rstl::string& path) {
  CFSEntry* entry = Find(mActive, handle);
  if (entry == nullptr) {
    entry = Find(mInactive, handle);
  }
  if (entry == nullptr) {
    entry = mCreate(handle, path);
    if (entry == nullptr) {
      return false;
    }
    if (!mInactive.Add(*entry)) {
      mDestroy(entry);
      return false;
    }
  }
  entry->AddRef();
  return true;
}

bool CFSHandleCache::DecRef(const ulong& handle) {
  CFSEntry* entry = Find(mActive, handle);
  if (entry == nullptr) {
    entry = Find(mInactive, handle);
  }
  if (entry == nullptr) {
    return false;
  }
  entry->DecRef();
  return true;
}

bool CFSHandleCache::DelRef(const ulong& handle) {
  if (CFSEntry* entry = Find(mActive, handle)) {
    entry->DecRef();
    if (entry->GetRefCount() == 0) {
      mActive.RemoveFound(*entry);
      entry->Invalidate();
      mDestroy(entry);
    }
    return true;
  }
  if (CFSEntry* entry = Find(mInactive, handle)) {
    entry->DecRef();
    if (entry->GetRefCount() == 0) {
      mInactive.RemoveFound(*entry);
      mDestroy(entry);
    }
    return true;
  }
  return false;
}

CFSEntry* CFSHandleCache::GetRef(const ulong& handle) {
  CFSEntry* entry = Find(mActive, handle);
  if (entry != nullptr) {
    return entry;
  }
  entry = Find(mInactive, handle); // it has to be there
  mInactive.RemoveFound(*entry);
  if (!mActive.Add(*entry)) {
    CFSEntry* oldest = static_cast< CFSEntry* >(mActive.Pop());
    oldest->Invalidate();
    mInactive.Add(*oldest);
    if (!mActive.Add(*entry)) {
      return nullptr;
    }
  }
  if (entry->Validate()) {
    return entry;
  }
  mActive.RemoveFound(*entry);
  mInactive.Add(*entry);
  return nullptr;
}

void CFSHandleCache::CleanRefs() {
  while (!mActive.IsEmpty()) {
    CFSEntry* entry = static_cast< CFSEntry* >(mActive.Pop());
    entry->Invalidate();
    mInactive.Add(*entry);
  }
  CFSList unused;
  mInactive.RemoveIf(unused, IsUnused, nullptr);
  while (!unused.IsEmpty()) {
    CFSEntry* entry = static_cast< CFSEntry* >(unused.Front());
    unused.PopFront();
    mDestroy(entry);
  }
}

const char* CFSHandleCache::GetPath(const ulong& handle) {
  CFSEntry* entry = Find(mActive, handle);
  if (entry == nullptr) {
    entry = Find(mInactive, handle);
  }
  return entry != nullptr ? entry->GetPath().data() : nullptr;
}
