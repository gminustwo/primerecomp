#include "Kyoto/FileSystem/CFSWorker.hpp"

static bool MatchesId(const IFSNode& node, const void* id) {
  return static_cast< const IFSCommand& >(node).Compare(*static_cast< const CFSId* >(id));
}

static bool PrintCommand(const IFSNode& node, const void*) {
  static_cast< const IFSCommand& >(node).Print();
  return true;
}

static bool WaitsForCommand(const IFSNode& node, const void* command) {
  return static_cast< const CFSEventNode& >(node).Compare(
      *static_cast< const IFSCommand* >(command));
}

CFSWorker::CFSWorker() {}

bool CFSWorker::Issue(IFSCommand& command, IFSScheduler& scheduler) {
  return scheduler.Add(command);
}

bool CFSWorker::IssueToFront(IFSCommand& command, IFSScheduler& scheduler) {
  return scheduler.AddToFront(command);
}

bool CFSWorker::Find(const CFSId& id, IFSScheduler& scheduler) const {
  return scheduler.Find(&MatchesId, &id);
}

bool CFSWorker::Cancel(const CFSId& id, IFSScheduler& scheduler, IFSQueue& queue) {
  if (!scheduler.RemoveOne(queue, &MatchesId, &id)) {
    return false;
  }
  Cancel(static_cast< IFSCommand& >(*queue.Pop()));
  return true;
}

bool CFSWorker::Wait(const CFSId& id, IFSScheduler& scheduler, IFSQueue& queue) {
  if (scheduler.Find(&MatchesId, &id)) {
    for (;;) {
      scheduler.Pop(queue);
      IFSCommand& command = static_cast< IFSCommand& >(*queue.Pop());
      const bool found = command.Compare(id);
      if (!Execute(command)) {
        scheduler.AddToFront(command);
      } else if (found) {
        break;
      }
    }
  }
  return true;
}

void CFSWorker::Flush(IFSScheduler& scheduler, IFSQueue& queue) {
  scheduler.Empty(queue);
  while (!queue.IsEmpty()) {
    IFSCommand& command = static_cast< IFSCommand& >(*queue.Pop());
    while (!Execute(command)) {
    }
  }
}

void CFSWorker::Update(IFSScheduler& scheduler, IFSQueue& queue) {
  scheduler.Pop(queue);
  if (!queue.IsEmpty()) {
    IFSCommand& command = static_cast< IFSCommand& >(*queue.Pop());
    if (!Execute(command)) {
      scheduler.AddToFront(command);
    }
  }
}

void CFSWorker::Print(const IFSScheduler& scheduler) const {
  scheduler.Enumerate(&PrintCommand, nullptr);
}

bool CFSWorker::Execute(IFSCommand& command) { return command.Execute(); }

void CFSWorker::Cancel(IFSCommand& command) { command.Cancel(); }

CFSWorkerSimple::CFSWorkerSimple(ulong priorities) : mScheduler(priorities), mActive(false) {}

CFSWorkerSimple::~CFSWorkerSimple() {}

bool CFSWorkerSimple::Issue(IFSCommand& command) { return CFSWorker::Issue(command, mScheduler); }

bool CFSWorkerSimple::Cancel(const CFSId& id) {
  if (!mActive) {
    return false;
  }
  CFSQueueSimple queue;
  CFSWorker::Cancel(id, mScheduler, queue);
  return true;
}

bool CFSWorkerSimple::Wait(const CFSId& id) {
  if (!mActive) {
    return false;
  }
  CFSQueueSimple queue;
  CFSWorker::Wait(id, mScheduler, queue);
  return true;
}

void CFSWorkerSimple::Flush() {
  if (mActive) {
    CFSQueueSimple queue;
    CFSWorker::Flush(mScheduler, queue);
  }
}

void CFSWorkerSimple::Update() {
  if (mActive) {
    CFSQueueSimple queue;
    CFSWorker::Update(mScheduler, queue);
  }
}

void CFSWorkerSimple::Print() const { CFSWorker::Print(mScheduler); }

void CFSWorkerSimple::Suspend() { mActive = false; }

void CFSWorkerSimple::Resume() { mActive = true; }

bool CFSWorkerSimple::Execute(IFSCommand& command) { return CFSWorker::Execute(command); }

void CFSWorkerSimple::Cancel(IFSCommand& command) { CFSWorker::Cancel(command); }

CFSEventNode::CFSEventNode(const CFSId& id)
: mId(id), mEvent(CSynchronizationEvent::kS_Cleared, CSynchronizationEvent::kM_Automatic) {}

bool CFSEventNode::Wait() {
  mEvent.Wait();
  return true;
}

void CFSEventNode::Signal() { mEvent.Signal(); }

bool CFSEventNode::Compare(const IFSCommand& command) const { return command.Compare(mId); }

namespace {

// What the thread is told goes through its scheduler: a function of the worker's to call.
class CThreadCommand : public IFSCommand {
public:
  ulong Prioritize() override { return 0; }
  void Cancel() override {}
  void Print() const override {}
  bool Compare(const CFSId&) const override { return false; }
};

class CShutdownCommand : public CThreadCommand {
public:
  inline CShutdownCommand(void (*callback)(void*), void* context)
  : mCallback(callback), mContext(context) {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  bool Execute() override {
    mCallback(mContext);
    return true;
  }

private:
  void (*mCallback)(void*);
  void* mContext;
  SFSHook mHook;
};

class CWaitCommand : public CThreadCommand {
public:
  inline CWaitCommand(const CFSId& id, void (*callback)(const CFSId&, CFSEventNode&, void*),
                      void* context)
  : mId(id), mCallback(callback), mContext(context), mNode(id) {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  bool Execute() override {
    mCallback(mId, mNode, mContext);
    return true;
  }

  inline void Wait() { mNode.Wait(); }

private:
  CFSId mId;
  void (*mCallback)(const CFSId&, CFSEventNode&, void*);
  void* mContext;
  CFSEventNode mNode;
  SFSHook mHook;
};

class CFlushCommand : public CThreadCommand {
public:
  inline CFlushCommand(void (*callback)(CSynchronizationEvent&, void*), void* context)
  : mCallback(callback)
  , mContext(context)
  , mDone(CSynchronizationEvent::kS_Cleared, CSynchronizationEvent::kM_Automatic) {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  bool Execute() override {
    mCallback(mDone, mContext);
    return true;
  }

  inline void Wait() { mDone.Wait(); }

private:
  void (*mCallback)(CSynchronizationEvent&, void*);
  void* mContext;
  CSynchronizationEvent mDone;
  SFSHook mHook;
};

class CSuspendCommand : public CThreadCommand {
public:
  inline CSuspendCommand(void (*callback)(CSynchronizationEvent&, void*), void* context)
  : mCallback(callback)
  , mContext(context)
  , mDone(CSynchronizationEvent::kS_Cleared, CSynchronizationEvent::kM_Automatic) {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }
  bool Execute() override {
    mCallback(mDone, mContext);
    return true;
  }

  inline void Wait() { mDone.Wait(); }

private:
  void (*mCallback)(CSynchronizationEvent&, void*);
  void* mContext;
  CSynchronizationEvent mDone;
  SFSHook mHook;
};

} // namespace

CFSWorkerThreaded::CFSWorkerThreaded(ulong priorities, const rstl::string& name,
                                     CThread::ERunHint hint, CThread::EPriority priority)
: mScheduler(priorities)
, mResume(CSynchronizationEvent::kS_Cleared, CSynchronizationEvent::kM_Automatic)
, mShutdown(false) {
  mThread.Run(name, &StaticThreadMain, this, hint);
  mThread.SetPriority(priority);
}

int CFSWorkerThreaded::StaticThreadMain(void* self) {
  static_cast< CFSWorkerThreaded* >(self)->ThreadMain();
  return 0;
}

CFSWorkerThreaded::~CFSWorkerThreaded() {
  CShutdownCommand command(&StaticCallbackShutdown, this);
  IssueToFront(command, mScheduler);
  mThread.Join();
}

void CFSWorkerThreaded::StaticCallbackShutdown(void* self) {
  static_cast< CFSWorkerThreaded* >(self)->InstanceCallbackShutdown();
}

bool CFSWorkerThreaded::Issue(IFSCommand& command) {
  return CFSWorker::Issue(command, mScheduler);
}

bool CFSWorkerThreaded::Cancel(const CFSId& id) {
  CFSQueueSimple queue;
  return CFSWorker::Cancel(id, mScheduler, queue);
}

bool CFSWorkerThreaded::Wait(const CFSId& id) {
  CWaitCommand command(id, &StaticCallbackWait, this);
  IssueToFront(command, mScheduler);
  command.Wait();
  return true;
}

void CFSWorkerThreaded::StaticCallbackWait(const CFSId& id, CFSEventNode& node, void* self) {
  static_cast< CFSWorkerThreaded* >(self)->InstanceCallbackWait(id, node);
}

void CFSWorkerThreaded::Flush() {
  CFlushCommand command(&StaticCallbackFlush, this);
  IssueToFront(command, mScheduler);
  command.Wait();
}

void CFSWorkerThreaded::StaticCallbackFlush(CSynchronizationEvent& done, void* self) {
  static_cast< CFSWorkerThreaded* >(self)->InstanceCallbackFlush(done);
}

void CFSWorkerThreaded::Update() {}

void CFSWorkerThreaded::Print() const { CFSWorker::Print(mScheduler); }

void CFSWorkerThreaded::Suspend() {
  CSuspendCommand command(&StaticCallbackSuspend, this);
  IssueToFront(command, mScheduler);
  command.Wait();
}

void CFSWorkerThreaded::StaticCallbackSuspend(CSynchronizationEvent& done, void* self) {
  static_cast< CFSWorkerThreaded* >(self)->InstanceCallbackSuspend(done);
}

void CFSWorkerThreaded::Resume() { mResume.Signal(); }

// The game's own mistake, here and in Cancel: of several who wait for the same command, only the
// first hears about it.
bool CFSWorkerThreaded::Execute(IFSCommand& command) {
  CFSList waiting;
  mWaiting.RemoveIf(waiting, &WaitsForCommand, &command);
  const bool done = CFSWorker::Execute(command);
  if (!waiting.IsEmpty()) {
    CFSEventNode& node = static_cast< CFSEventNode& >(*waiting.Front());
    waiting.PopFront();
    if (done) {
      node.Signal();
    } else {
      mWaiting.PushBack(node);
    }
  }
  return done;
}

void CFSWorkerThreaded::Cancel(IFSCommand& command) {
  CFSList waiting;
  mWaiting.RemoveIf(waiting, &WaitsForCommand, &command);
  CFSWorker::Cancel(command);
  if (!waiting.IsEmpty()) {
    CFSEventNode& node = static_cast< CFSEventNode& >(*waiting.Front());
    waiting.PopFront();
    node.Signal();
  }
}

void CFSWorkerThreaded::StaticCallbackCancel(const CFSId& id, CSynchronizationEvent& done,
                                             void* self) {
  static_cast< CFSWorkerThreaded* >(self)->InstanceCallbackCancel(id, done);
}

void CFSWorkerThreaded::InstanceCallbackCancel(const CFSId& id, CSynchronizationEvent& done) {
  CFSQueueSimple queue;
  CFSWorker::Cancel(id, mScheduler, queue);
  done.Signal();
}

void CFSWorkerThreaded::InstanceCallbackWait(const CFSId& id, CFSEventNode& node) {
  if (Find(id, mScheduler)) {
    mWaiting.PushBack(node);
  } else {
    node.Signal();
  }
}

void CFSWorkerThreaded::InstanceCallbackFlush(CSynchronizationEvent& done) {
  CFSQueueSimple queue;
  CFSWorker::Flush(mScheduler, queue);
  done.Signal();
}

void CFSWorkerThreaded::InstanceCallbackSuspend(CSynchronizationEvent& done) {
  done.Signal();
  mResume.Wait();
}

void CFSWorkerThreaded::InstanceCallbackShutdown() { mShutdown = true; }

void CFSWorkerThreaded::ThreadMain() {
  while (!mShutdown) {
    CFSQueueSimple queue;
    CFSWorker::Update(mScheduler, queue);
  }
}
