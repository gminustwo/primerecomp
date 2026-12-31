#pragma once

#include "types.h"

class IFSNode;

// Where a node keeps its neighbors.
struct SFSHook {
  inline SFSHook() : mPrev(nullptr), mNext(nullptr) {}
  inline ~SFSHook() { (void)0; } // other builds check here that it isn't in a list

  IFSNode* mPrev;
  IFSNode* mNext;
};

// What a CFSList holds.
class IFSNode {
public:
  virtual ~IFSNode() {}
  virtual SFSHook& Hook() = 0;
  virtual const SFSHook& Hook() const = 0;
};

// Doubly linked through the nodes' own hooks; it doesn't own them.
class CFSList {
public:
  CFSList();
  inline ~CFSList() {
    for (IFSNode* node = mFirst; node != nullptr;) {
      IFSNode* next = node->Hook().mNext;
      Unlink(node);
      node = next;
    }
  }

  void PushFront(const IFSNode& node);
  void PushBack(const IFSNode& node);
  void PopFront();
  void PopBack();
  IFSNode* Front();
  IFSNode* Back();
  inline bool IsEmpty() const { return mFirst == nullptr; }
  inline ulong GetCount() const { return mCount; }

  // These stop, and return false, as soon as the visitor returns false.
  bool Traverse(bool (*visit)(const IFSNode&, const void*), void* context) const;
  bool RTraverse(bool (*visit)(const IFSNode&, const void*), void* context) const;
  bool Find(const IFSNode& node) const;
  bool FindIf(bool (*predicate)(const IFSNode&, const void*), const void* context) const;
  bool Remove(const IFSNode& node);
  void RemoveFound(const IFSNode& node);
  void RemoveIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                const void* context);
  void RemoveFirstIf(CFSList& removed, bool (*predicate)(const IFSNode&, const void*),
                     const void* context);

private:
  inline void Unlink(IFSNode* node) {
    if (mFirst == node) {
      mFirst = node->Hook().mNext;
    }
    if (mLast == node) {
      mLast = node->Hook().mPrev;
    }
    --mCount;
    SFSHook& hook = node->Hook();
    if (hook.mPrev != nullptr) {
      hook.mPrev->Hook().mNext = hook.mNext;
    }
    if (hook.mNext != nullptr) {
      hook.mNext->Hook().mPrev = hook.mPrev;
    }
    hook.mPrev = nullptr;
    hook.mNext = nullptr;
  }

  IFSNode* mFirst;
  IFSNode* mLast;
  ulong mCount;
};
CHECK_SIZEOF(CFSList, 0x18);
