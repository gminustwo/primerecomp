#pragma once

#include "Kyoto/FileSystem/CFSQueue.hpp"
#include "Kyoto/Threads/CConditionVariable.hpp"
#include "Kyoto/Threads/CMutex.hpp"

// What the schedulers share: each passes in its own queue.
class CFSScheduler {
public:
  CFSScheduler();

  bool Add(IFSEntry& entry, IFSQueue& queue);
  bool AddToFront(IFSEntry& entry, IFSQueue& queue);
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context,
            const IFSQueue& queue) const;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context, IFSQueue& queue);
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context, IFSQueue& queue);
  void Pop(IFSQueue& popped, IFSQueue& queue);
  void Empty(IFSQueue& popped, IFSQueue& queue);
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context,
                const IFSQueue& queue) const;
};

class CFSSchedulerSimple : public CFSScheduler, public IFSScheduler {
public:
  explicit CFSSchedulerSimple(ulong priorities);

  bool Add(IFSEntry& entry) override;
  bool AddToFront(IFSEntry& entry) override;
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const override;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context) override;
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context) override;
  void Pop(IFSQueue& popped) override;
  void Empty(IFSQueue& popped) override;
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const override;

private:
  CFSQueuePriority mQueue;
};
CHECK_SIZEOF(CFSSchedulerSimple, 0x20);

// For several threads; Pop waits for an entry.
class CFSSchedulerBlocking : public CFSScheduler, public IFSScheduler {
public:
  explicit CFSSchedulerBlocking(ulong priorities);

  bool Add(IFSEntry& entry) override;
  bool AddToFront(IFSEntry& entry) override;
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const override;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context) override;
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context) override;
  void Pop(IFSQueue& popped) override;
  void Empty(IFSQueue& popped) override;
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const override;

private:
  CFSQueuePriority mQueue;
  mutable CMutex mMutex;
  CConditionVariable mAdded;
  ulong mCount;
};
CHECK_SIZEOF(CFSSchedulerBlocking, 0x50);
