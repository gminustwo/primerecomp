#pragma once

#include "Kyoto/FileSystem/IFSInterfaces.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// First in, first out.
class CFSQueue {
public:
  CFSQueue();

  bool Add(IFSEntry& entry);
  bool AddToFront(IFSEntry& entry);
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context);
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context);
  bool IsEmpty() const;
  IFSEntry* Pop();
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const;

private:
  CFSList mEntries;
};
CHECK_SIZEOF(CFSQueue, 0x18);

class CFSQueueSimple : public IFSQueue {
public:
  CFSQueueSimple();

  bool Add(IFSEntry& entry) override;
  bool AddToFront(IFSEntry& entry) override;
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const override;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context) override;
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context) override;
  bool IsEmpty() const override;
  IFSEntry* Pop() override;
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const override;

private:
  CFSQueue mQueue;
};
CHECK_SIZEOF(CFSQueueSimple, 0x20);

// One queue for each priority; 0 comes first.
class CFSQueuePriority : public IFSQueue {
public:
  explicit CFSQueuePriority(ulong priorities);

  bool Add(IFSEntry& entry) override;
  bool AddToFront(IFSEntry& entry) override;
  bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const override;
  void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
              const void* context) override;
  bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                 const void* context) override;
  bool IsEmpty() const override;
  IFSEntry* Pop() override;
  int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const override;

private:
  rstl::vector< CFSQueue > mQueues;
};
CHECK_SIZEOF(CFSQueuePriority, 0x18);
