#include "Kyoto/FileSystem/CFSScheduler.hpp"

CFSScheduler::CFSScheduler() {}

bool CFSScheduler::Add(IFSEntry& entry, IFSQueue& queue) { return queue.Add(entry); }

bool CFSScheduler::AddToFront(IFSEntry& entry, IFSQueue& queue) { return queue.AddToFront(entry); }

bool CFSScheduler::Find(bool (*predicate)(const IFSNode&, const void*), const void* context,
                        const IFSQueue& queue) const {
  return queue.Find(predicate, context);
}

void CFSScheduler::Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                          const void* context, IFSQueue& queue) {
  queue.Remove(removed, predicate, context);
}

bool CFSScheduler::RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                             const void* context, IFSQueue& queue) {
  return queue.RemoveOne(removed, predicate, context);
}

void CFSScheduler::Pop(IFSQueue& popped, IFSQueue& queue) {
  if (!queue.IsEmpty()) {
    popped.Add(*queue.Pop());
  }
}

void CFSScheduler::Empty(IFSQueue& popped, IFSQueue& queue) {
  while (!queue.IsEmpty()) {
    popped.Add(*queue.Pop());
  }
}

int CFSScheduler::Enumerate(bool (*visit)(const IFSNode&, const void*), void* context,
                            const IFSQueue& queue) const {
  return queue.Enumerate(visit, context);
}

CFSSchedulerSimple::CFSSchedulerSimple(ulong priorities) : mQueue(priorities) {}

bool CFSSchedulerSimple::Add(IFSEntry& entry) { return CFSScheduler::Add(entry, mQueue); }

bool CFSSchedulerSimple::AddToFront(IFSEntry& entry) {
  return CFSScheduler::AddToFront(entry, mQueue);
}

bool CFSSchedulerSimple::Find(bool (*predicate)(const IFSNode&, const void*),
                              const void* context) const {
  return CFSScheduler::Find(predicate, context, mQueue);
}

void CFSSchedulerSimple::Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                                const void* context) {
  CFSScheduler::Remove(removed, predicate, context, mQueue);
}

bool CFSSchedulerSimple::RemoveOne(IFSQueue& removed,
                                   bool (*predicate)(const IFSNode&, const void*),
                                   const void* context) {
  return CFSScheduler::RemoveOne(removed, predicate, context, mQueue);
}

void CFSSchedulerSimple::Pop(IFSQueue& popped) { CFSScheduler::Pop(popped, mQueue); }

void CFSSchedulerSimple::Empty(IFSQueue& popped) { CFSScheduler::Empty(popped, mQueue); }

int CFSSchedulerSimple::Enumerate(bool (*visit)(const IFSNode&, const void*),
                                  void* context) const {
  return CFSScheduler::Enumerate(visit, context, mQueue);
}

CFSSchedulerBlocking::CFSSchedulerBlocking(ulong priorities)
: mQueue(priorities), mMutex(CMutex::kR_No), mCount(0) {}

bool CFSSchedulerBlocking::Add(IFSEntry& entry) {
  mMutex.Lock();
  const bool added = CFSScheduler::Add(entry, mQueue);
  if (added) {
    ++mCount;
    mAdded.Broadcast();
  }
  mMutex.Unlock();
  return added;
}

bool CFSSchedulerBlocking::AddToFront(IFSEntry& entry) {
  mMutex.Lock();
  const bool added = CFSScheduler::AddToFront(entry, mQueue);
  if (added) {
    ++mCount;
    mAdded.Broadcast();
  }
  mMutex.Unlock();
  return added;
}

bool CFSSchedulerBlocking::Find(bool (*predicate)(const IFSNode&, const void*),
                                const void* context) const {
  mMutex.Lock();
  const bool found = CFSScheduler::Find(predicate, context, mQueue);
  mMutex.Unlock();
  return found;
}

// The game's own mistake: it counts one entry, however many were removed.
void CFSSchedulerBlocking::Remove(IFSQueue& removed,
                                  bool (*predicate)(const IFSNode&, const void*),
                                  const void* context) {
  mMutex.Lock();
  CFSScheduler::Remove(removed, predicate, context, mQueue);
  if (!removed.IsEmpty()) {
    --mCount;
  }
  mMutex.Unlock();
}

bool CFSSchedulerBlocking::RemoveOne(IFSQueue& removed,
                                     bool (*predicate)(const IFSNode&, const void*),
                                     const void* context) {
  mMutex.Lock();
  CFSScheduler::RemoveOne(removed, predicate, context, mQueue);
  const bool found = !removed.IsEmpty();
  if (found) {
    --mCount;
  }
  mMutex.Unlock();
  return found;
}

void CFSSchedulerBlocking::Pop(IFSQueue& popped) {
  mMutex.Lock();
  while (mCount == 0) {
    mAdded.Wait(mMutex);
  }
  --mCount;
  CFSScheduler::Pop(popped, mQueue);
  mMutex.Unlock();
}

void CFSSchedulerBlocking::Empty(IFSQueue& popped) {
  mMutex.Lock();
  CFSScheduler::Empty(popped, mQueue);
  mCount = 0;
  mMutex.Unlock();
}

int CFSSchedulerBlocking::Enumerate(bool (*visit)(const IFSNode&, const void*),
                                    void* context) const {
  mMutex.Lock();
  const int count = CFSScheduler::Enumerate(visit, context, mQueue);
  mMutex.Unlock();
  return count;
}
