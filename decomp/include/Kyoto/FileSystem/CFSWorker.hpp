#pragma once

#include "Kyoto/FileSystem/CFSId.hpp"
#include "Kyoto/FileSystem/CFSScheduler.hpp"
#include "Kyoto/Threads/CSynchronizationEvent.hpp"
#include "Kyoto/Threads/CThread.hpp"

// What the workers share: each passes in its own scheduler, and a queue for what comes out of it.
class CFSWorker {
public:
  CFSWorker();

  virtual bool Execute(IFSCommand& command);
  virtual void Cancel(IFSCommand& command);

  bool Issue(IFSCommand& command, IFSScheduler& scheduler);
  bool IssueToFront(IFSCommand& command, IFSScheduler& scheduler);
  bool Find(const CFSId& id, IFSScheduler& scheduler) const;
  bool Cancel(const CFSId& id, IFSScheduler& scheduler, IFSQueue& queue);
  // Runs commands until it has done the one with this id.
  bool Wait(const CFSId& id, IFSScheduler& scheduler, IFSQueue& queue);
  void Flush(IFSScheduler& scheduler, IFSQueue& queue);
  void Update(IFSScheduler& scheduler, IFSQueue& queue);
  void Print(const IFSScheduler& scheduler) const;
};
CHECK_SIZEOF(CFSWorker, 0x8);

// Works when it's told to, in the caller's thread.
class CFSWorkerSimple : public CFSWorker, public IFSWorker {
public:
  explicit CFSWorkerSimple(ulong priorities);
  ~CFSWorkerSimple() override;

  bool Execute(IFSCommand& command) override;
  void Cancel(IFSCommand& command) override;

  bool Issue(IFSCommand& command) override;
  bool Cancel(const CFSId& id) override;
  bool Wait(const CFSId& id) override;
  void Flush() override;
  void Update() override;
  void Print() const override;
  void Suspend() override;
  void Resume() override;

private:
  CFSSchedulerSimple mScheduler;
  bool mActive;
};
CHECK_SIZEOF(CFSWorkerSimple, 0x38);

// Someone who waits for a command.
class CFSEventNode : public IFSNode {
public:
  explicit CFSEventNode(const CFSId& id);
  ~CFSEventNode() override {}

  SFSHook& Hook() override { return mHook; }
  const SFSHook& Hook() const override { return mHook; }

  bool Wait();
  void Signal();
  bool Compare(const IFSCommand& command) const;

private:
  CFSId mId;
  CSynchronizationEvent mEvent;
  SFSHook mHook;
};
CHECK_SIZEOF(CFSEventNode, 0x30);

// Works in its own thread. What it's told to do besides the commands comes to it as commands, too.
class CFSWorkerThreaded : public CFSWorker, public IFSWorker {
public:
  CFSWorkerThreaded(ulong priorities, const rstl::string& name, CThread::ERunHint hint,
                    CThread::EPriority priority);
  ~CFSWorkerThreaded() override;

  bool Execute(IFSCommand& command) override;
  void Cancel(IFSCommand& command) override;

  bool Issue(IFSCommand& command) override;
  bool Cancel(const CFSId& id) override;
  bool Wait(const CFSId& id) override;
  void Flush() override;
  void Update() override;
  void Print() const override;
  void Suspend() override;
  void Resume() override;

private:
  static int StaticThreadMain(void* self);
  static void StaticCallbackShutdown(void* self);
  static void StaticCallbackWait(const CFSId& id, CFSEventNode& node, void* self);
  static void StaticCallbackFlush(CSynchronizationEvent& done, void* self);
  static void StaticCallbackSuspend(CSynchronizationEvent& done, void* self);
  static void StaticCallbackCancel(const CFSId& id, CSynchronizationEvent& done, void* self);

  void ThreadMain();
  void InstanceCallbackShutdown();
  void InstanceCallbackWait(const CFSId& id, CFSEventNode& node);
  void InstanceCallbackFlush(CSynchronizationEvent& done);
  void InstanceCallbackSuspend(CSynchronizationEvent& done);
  void InstanceCallbackCancel(const CFSId& id, CSynchronizationEvent& done);

  CFSSchedulerBlocking mScheduler;
  CFSList mWaiting; // CFSEventNodes
  CThread mThread;
  CSynchronizationEvent mResume;
  bool mShutdown;
};
CHECK_SIZEOF(CFSWorkerThreaded, 0xe0);
