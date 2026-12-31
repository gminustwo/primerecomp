#pragma once

#include "Kyoto/FileSystem/CFSList.hpp"
#include "types.h"

class CFSCommand;
class CFSId;
class CFSRequest;

class IFSEntry : public IFSNode {
public:
  // Which of a CFSQueuePriority's queues it goes to.
  virtual ulong Prioritize() = 0;
};

class IFSCommand : public IFSEntry {
public:
  // False when there is more to do: the command then runs again.
  virtual bool Execute() = 0;
  virtual void Cancel() = 0;
  virtual void Print() const = 0;
  virtual bool Compare(const CFSId& id) const = 0;
};

class IFSRequest : public IFSNode {
public:
  virtual bool HasError() const = 0;
  virtual bool IsComplete() const = 0;
  virtual bool Compare(const CFSId& id) const = 0;
};

class IFSReqList {
public:
  virtual ~IFSReqList() {}
  virtual void Add(IFSRequest& request) = 0;
  virtual bool Find(bool& complete, const CFSId& id) const = 0;
  virtual void Remove(CFSList& completed) = 0;
};

class IFSQueue {
public:
  virtual ~IFSQueue() {}
  virtual bool Add(IFSEntry& entry) = 0;
  virtual bool AddToFront(IFSEntry& entry) = 0;
  virtual bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const = 0;
  virtual void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                      const void* context) = 0;
  virtual bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                         const void* context) = 0;
  virtual bool IsEmpty() const = 0;
  virtual IFSEntry* Pop() = 0;
  virtual int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const = 0;
};

class IFSScheduler {
public:
  virtual ~IFSScheduler() {}
  virtual bool Add(IFSEntry& entry) = 0;
  virtual bool AddToFront(IFSEntry& entry) = 0;
  virtual bool Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const = 0;
  virtual void Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                      const void* context) = 0;
  virtual bool RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                         const void* context) = 0;
  virtual void Pop(IFSQueue& popped) = 0;
  virtual void Empty(IFSQueue& popped) = 0;
  virtual int Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const = 0;
};

class IFSWorker {
public:
  virtual ~IFSWorker() {}
  virtual bool Issue(IFSCommand& command) = 0;
  virtual bool Cancel(const CFSId& id) = 0;
  virtual bool Wait(const CFSId& id) = 0;
  virtual void Flush() = 0;
  virtual void Update() = 0;
  virtual void Print() const = 0;
  virtual void Suspend() = 0;
  virtual void Resume() = 0;
};

class IFSDevice {
public:
  virtual ~IFSDevice() {}
  virtual void Run(CFSCommand& command) = 0;
  virtual CFSId Issue(CFSRequest& request) = 0;
  virtual bool Cancel(const CFSId& id) = 0;
  virtual bool Wait(const CFSId& id) = 0;
  virtual void Flush() = 0;
  virtual void Update() = 0;
  virtual void Print() const = 0;
  virtual bool IsPending(const CFSId& id) = 0;
  virtual void Clean(CFSList& completed) = 0;
  virtual void Suspend() = 0;
  virtual void Resume() = 0;
};
