#include "Kyoto/FileSystem/CFSDevice.hpp"

#include "Kyoto/FileSystem/CFSRequest.hpp"

CFSDevice::CFSDevice() {}

void CFSDevice::Run(CFSCommand& command, IFSWorker& worker) {
  const CFSId id = command.GetId();
  worker.Issue(command);
  worker.Wait(id);
}

CFSId CFSDevice::Issue(CFSRequest& request, IFSWorker& worker, IFSReqList& requests) {
  requests.Add(request);
  return request.Issue(worker);
}

bool CFSDevice::Cancel(const CFSId& id, IFSWorker& worker) { return worker.Cancel(id); }

bool CFSDevice::Wait(const CFSId& id, IFSWorker& worker) { return worker.Wait(id); }

void CFSDevice::Flush(IFSWorker& worker) { worker.Flush(); }

void CFSDevice::Update(IFSWorker& worker) { worker.Update(); }

void CFSDevice::Print(const IFSWorker& worker) const { worker.Print(); }

bool CFSDevice::IsPending(const CFSId& id, IFSReqList& requests) {
  bool complete = false;
  return requests.Find(complete, id) && !complete;
}

void CFSDevice::Clean(CFSList& completed, IFSReqList& requests) { requests.Remove(completed); }

void CFSDevice::Suspend(IFSWorker& worker) { worker.Suspend(); }

void CFSDevice::Resume(IFSWorker& worker) { worker.Resume(); }

CFSDeviceSimple::CFSDeviceSimple(ulong priorities) : mWorker(priorities) {}

void CFSDeviceSimple::Run(CFSCommand& command) { CFSDevice::Run(command, mWorker); }

CFSId CFSDeviceSimple::Issue(CFSRequest& request) {
  return CFSDevice::Issue(request, mWorker, mRequests);
}

bool CFSDeviceSimple::Cancel(const CFSId& id) { return CFSDevice::Cancel(id, mWorker); }

bool CFSDeviceSimple::Wait(const CFSId& id) { return CFSDevice::Wait(id, mWorker); }

void CFSDeviceSimple::Flush() { CFSDevice::Flush(mWorker); }

void CFSDeviceSimple::Update() { CFSDevice::Update(mWorker); }

void CFSDeviceSimple::Print() const { CFSDevice::Print(mWorker); }

bool CFSDeviceSimple::IsPending(const CFSId& id) { return CFSDevice::IsPending(id, mRequests); }

void CFSDeviceSimple::Clean(CFSList& completed) { CFSDevice::Clean(completed, mRequests); }

void CFSDeviceSimple::Suspend() { CFSDevice::Suspend(mWorker); }

void CFSDeviceSimple::Resume() { CFSDevice::Resume(mWorker); }

CFSDeviceThreaded::CFSDeviceThreaded(ulong priorities, const rstl::string& name,
                                     CThread::ERunHint hint, CThread::EPriority priority)
: mWorker(priorities, name, hint, priority) {}

void CFSDeviceThreaded::Run(CFSCommand& command) { CFSDevice::Run(command, mWorker); }

CFSId CFSDeviceThreaded::Issue(CFSRequest& request) {
  return CFSDevice::Issue(request, mWorker, mRequests);
}

bool CFSDeviceThreaded::Cancel(const CFSId& id) { return CFSDevice::Cancel(id, mWorker); }

bool CFSDeviceThreaded::Wait(const CFSId& id) { return CFSDevice::Wait(id, mWorker); }

void CFSDeviceThreaded::Flush() { CFSDevice::Flush(mWorker); }

void CFSDeviceThreaded::Update() { CFSDevice::Update(mWorker); }

void CFSDeviceThreaded::Print() const { CFSDevice::Print(mWorker); }

bool CFSDeviceThreaded::IsPending(const CFSId& id) { return CFSDevice::IsPending(id, mRequests); }

void CFSDeviceThreaded::Clean(CFSList& completed) { CFSDevice::Clean(completed, mRequests); }

void CFSDeviceThreaded::Suspend() { CFSDevice::Suspend(mWorker); }

void CFSDeviceThreaded::Resume() { CFSDevice::Resume(mWorker); }
