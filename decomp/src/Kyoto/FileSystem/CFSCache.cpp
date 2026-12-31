#include "Kyoto/FileSystem/CFSCache.hpp"

CFSCache::CFSCache(ulong maxCount) : mMaxCount(maxCount) {}

bool CFSCache::Add(const IFSNode& node) {
  if (mList.GetCount() < mMaxCount) {
    mList.PushFront(node);
    return true;
  }
  return false;
}

bool CFSCache::Find(const IFSNode& node) {
  if (mList.IsEmpty()) {
    return false;
  }
  if (mList.Front() == &node) {
    return true;
  }
  if (mList.Remove(node)) {
    mList.PushFront(node);
    return true;
  }
  return false;
}

bool CFSCache::FindIf(bool (*predicate)(const IFSNode&, const void*), const void* context) {
  if (mList.IsEmpty()) {
    return false;
  }
  if (predicate(*mList.Front(), context)) {
    return true;
  }
  CFSList found;
  mList.RemoveFirstIf(found, predicate, context);
  if (!found.IsEmpty()) {
    IFSNode* node = found.Front();
    found.PopFront();
    mList.PushFront(*node);
    return true;
  }
  return false;
}

bool CFSCache::Remove(const IFSNode& node) { return mList.Remove(node); }

void CFSCache::RemoveFound(const IFSNode& node) { mList.RemoveFound(node); }

void CFSCache::RemoveIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                        const void* context) {
  mList.RemoveIf(removed, predicate, context);
}

bool CFSCache::IsEmpty() { return mList.IsEmpty(); }

IFSNode* CFSCache::Pop() {
  IFSNode* node = mList.Back();
  mList.PopBack();
  return node;
}
