#include "Kyoto/FileSystem/CFSQueue.hpp"

CFSQueue::CFSQueue() {}

bool CFSQueue::Add(IFSEntry& entry) {
  mEntries.PushBack(entry);
  return true;
}

bool CFSQueue::AddToFront(IFSEntry& entry) {
  mEntries.PushFront(entry);
  return true;
}

bool CFSQueue::Find(bool (*predicate)(const IFSNode&, const void*), const void* context) const {
  return mEntries.FindIf(predicate, context);
}

void CFSQueue::Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                      const void* context) {
  CFSList found;
  mEntries.RemoveIf(found, predicate, context);
  while (!found.IsEmpty()) {
    IFSNode* node = found.Front();
    found.PopFront();
    removed.Add(static_cast< IFSEntry& >(*node));
  }
}

bool CFSQueue::RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                         const void* context) {
  CFSList found;
  mEntries.RemoveFirstIf(found, predicate, context);
  if (found.IsEmpty()) {
    return false;
  }
  IFSNode* node = found.Front();
  found.PopFront();
  removed.Add(static_cast< IFSEntry& >(*node));
  return true;
}

bool CFSQueue::IsEmpty() const { return mEntries.IsEmpty(); }

IFSEntry* CFSQueue::Pop() {
  IFSNode* node = mEntries.Front();
  mEntries.PopFront();
  return static_cast< IFSEntry* >(node);
}

int CFSQueue::Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const {
  mEntries.Traverse(visit, context);
  return int(mEntries.GetCount());
}

CFSQueueSimple::CFSQueueSimple() {}

bool CFSQueueSimple::Add(IFSEntry& entry) { return mQueue.Add(entry); }

bool CFSQueueSimple::AddToFront(IFSEntry& entry) { return mQueue.AddToFront(entry); }

bool CFSQueueSimple::Find(bool (*predicate)(const IFSNode&, const void*),
                          const void* context) const {
  return mQueue.Find(predicate, context);
}

void CFSQueueSimple::Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                            const void* context) {
  mQueue.Remove(removed, predicate, context);
}

bool CFSQueueSimple::RemoveOne(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                               const void* context) {
  return mQueue.RemoveOne(removed, predicate, context);
}

bool CFSQueueSimple::IsEmpty() const { return mQueue.IsEmpty(); }

IFSEntry* CFSQueueSimple::Pop() { return mQueue.Pop(); }

int CFSQueueSimple::Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const {
  return mQueue.Enumerate(visit, context);
}

CFSQueuePriority::CFSQueuePriority(ulong priorities) : mQueues(priorities) {}

bool CFSQueuePriority::Add(IFSEntry& entry) { return mQueues[entry.Prioritize()].Add(entry); }

bool CFSQueuePriority::AddToFront(IFSEntry& entry) {
  return mQueues[entry.Prioritize()].AddToFront(entry);
}

bool CFSQueuePriority::Find(bool (*predicate)(const IFSNode&, const void*),
                            const void* context) const {
  for (const CFSQueue& queue : mQueues) {
    if (queue.Find(predicate, context)) {
      return true;
    }
  }
  return false;
}

void CFSQueuePriority::Remove(IFSQueue& removed, bool (*predicate)(const IFSNode&, const void*),
                              const void* context) {
  for (CFSQueue& queue : mQueues) {
    queue.Remove(removed, predicate, context);
  }
}

bool CFSQueuePriority::RemoveOne(IFSQueue& removed,
                                 bool (*predicate)(const IFSNode&, const void*),
                                 const void* context) {
  for (CFSQueue& queue : mQueues) {
    if (queue.RemoveOne(removed, predicate, context)) {
      return true;
    }
  }
  return false;
}

bool CFSQueuePriority::IsEmpty() const {
  for (const CFSQueue& queue : mQueues) {
    if (!queue.IsEmpty()) {
      return false;
    }
  }
  return true;
}

// Only for a queue that isn't empty.
IFSEntry* CFSQueuePriority::Pop() {
  CFSQueue* queue = mQueues.data();
  for (; queue != mQueues.data() + mQueues.size(); ++queue) {
    if (!queue->IsEmpty()) {
      break;
    }
  }
  return queue->Pop();
}

int CFSQueuePriority::Enumerate(bool (*visit)(const IFSNode&, const void*), void* context) const {
  int count = 0;
  for (const CFSQueue& queue : mQueues) {
    count += queue.Enumerate(visit, context);
  }
  return count;
}
