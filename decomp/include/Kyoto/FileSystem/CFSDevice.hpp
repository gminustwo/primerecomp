#pragma once

#include "Kyoto/FileSystem/CFSReqList.hpp"
#include "Kyoto/FileSystem/CFSWorker.hpp"

// What the devices share: each passes in its own worker and list of requests.
class CFSDevice {
public:
  CFSDevice();

  void Run(CFSCommand& command, IFSWorker& worker);
  CFSId Issue(CFSRequest& request, IFSWorker& worker, IFSReqList& requests);
  bool Cancel(const CFSId& id, IFSWorker& worker);
  bool Wait(const CFSId& id, IFSWorker& worker);
  void Flush(IFSWorker& worker);
  void Update(IFSWorker& worker);
  void Print(const IFSWorker& worker) const;
  bool IsPending(const CFSId& id, IFSReqList& requests);
  void Clean(CFSList& completed, IFSReqList& requests);
  void Suspend(IFSWorker& worker);
  void Resume(IFSWorker& worker);
};

class CFSDeviceSimple : public CFSDevice, public IFSDevice {
public:
  explicit CFSDeviceSimple(ulong priorities);

  void Run(CFSCommand& command) override;
  CFSId Issue(CFSRequest& request) override;
  bool Cancel(const CFSId& id) override;
  bool Wait(const CFSId& id) override;
  void Flush() override;
  void Update() override;
  void Print() const override;
  bool IsPending(const CFSId& id) override;
  void Clean(CFSList& completed) override;
  void Suspend() override;
  void Resume() override;

private:
  CFSWorkerSimple mWorker;
  CFSReqListSimple mRequests;
};
CHECK_SIZEOF(CFSDeviceSimple, 0x68);

class CFSDeviceThreaded : public CFSDevice, public IFSDevice {
public:
  CFSDeviceThreaded(ulong priorities, const rstl::string& name, CThread::ERunHint hint,
                    CThread::EPriority priority);

  void Run(CFSCommand& command) override;
  CFSId Issue(CFSRequest& request) override;
  bool Cancel(const CFSId& id) override;
  bool Wait(const CFSId& id) override;
  void Flush() override;
  void Update() override;
  void Print() const override;
  bool IsPending(const CFSId& id) override;
  void Clean(CFSList& completed) override;
  void Suspend() override;
  void Resume() override;

private:
  CFSWorkerThreaded mWorker;
  CFSReqListProtected mRequests;
};
CHECK_SIZEOF(CFSDeviceThreaded, 0x130);
