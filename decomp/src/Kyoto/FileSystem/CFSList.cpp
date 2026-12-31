#include "Kyoto/FileSystem/CFSList.hpp"

CFSList::CFSList() : mFirst(nullptr), mLast(nullptr), mCount(0) {}

void CFSList::PushFront(const IFSNode& node) {
  IFSNode* added = const_cast< IFSNode* >(&node);
  IFSNode* first = mFirst;
  SFSHook& hook = added->Hook();
  if (first != nullptr) {
    SFSHook& firstHook = first->Hook();
    hook.mPrev = nullptr;
    hook.mNext = first;
    firstHook.mPrev = added;
  } else {
    hook.mPrev = nullptr;
    hook.mNext = nullptr;
  }
  ++mCount;
  if (mFirst == first) {
    mFirst = added;
  }
  if (mLast == nullptr) {
    mLast = added;
  }
}

void CFSList::PushBack(const IFSNode& node) {
  IFSNode* added = const_cast< IFSNode* >(&node);
  IFSNode* last = mLast;
  SFSHook& hook = added->Hook();
  if (last != nullptr) {
    SFSHook& lastHook = last->Hook();
    hook.mPrev = last;
    lastHook.mNext = added;
  } else {
    hook.mPrev = nullptr;
  }
  hook.mNext = nullptr;
  ++mCount;
  if (mFirst == nullptr) {
    mFirst = added;
  }
  if (mLast == last) {
    mLast = added;
  }
}

void CFSList::PopFront() { Unlink(mFirst); }

void CFSList::PopBack() { Unlink(mLast); }

IFSNode* CFSList::Front() { return mFirst; }

IFSNode* CFSList::Back() { return mLast; }

bool CFSList::Traverse(bool (*visit)(const IFSNode&, const void*), void* context) const {
  for (const IFSNode* node = mFirst; node != nullptr; node = node->Hook().mNext) {
    if (!visit(*node, context)) {
      return false;
    }
  }
  return true;
}

bool CFSList::RTraverse(bool (*visit)(const IFSNode&, const void*), void* context) const {
  for (const IFSNode* node = mLast; node != nullptr; node = node->Hook().mPrev) {
    if (!visit(*node, context)) {
      return false;
    }
  }
  return true;
}

bool CFSList::Find(const IFSNode& node) const {
  for (const IFSNode* it = mFirst; it != nullptr; it = it->Hook().mNext) {
    if (it == &node) {
      return true;
    }
  }
  return false;
}

bool CFSList::FindIf(bool (*predicate)(const IFSNode&, const void*), const void* context) const {
  for (const IFSNode* node = mFirst; node != nullptr; node = node->Hook().mNext) {
    if (predicate(*node, context)) {
      return true;
    }
  }
  return false;
}

bool CFSList::Remove(const IFSNode& node) {
  for (IFSNode* it = mFirst; it != nullptr;) {
    IFSNode* next = it->Hook().mNext;
    if (it == &node) {
      Unlink(it);
      return true;
    }
    it = next;
  }
  return false;
}

void CFSList::RemoveFound(const IFSNode& node) {
  IFSNode* found = const_cast< IFSNode* >(&node);
  found->Hook();
  Unlink(found);
}

void CFSList::RemoveIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                       const void* context) {
  for (IFSNode* node = mFirst; node != nullptr;) {
    const bool matches = predicate(*node, context);
    IFSNode* next = node->Hook().mNext;
    if (matches) {
      Unlink(node);
      removed.PushBack(*node);
    }
    node = next;
  }
}

void CFSList::RemoveFirstIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                            const void* context) {
  for (IFSNode* node = mFirst; node != nullptr;) {
    const bool matches = predicate(*node, context);
    IFSNode* next = node->Hook().mNext;
    if (matches) {
      Unlink(node);
      removed.PushBack(*node);
      return;
    }
    node = next;
  }
}
