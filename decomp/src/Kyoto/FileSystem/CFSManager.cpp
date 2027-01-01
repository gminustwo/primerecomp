#include "Kyoto/FileSystem/CFSManager.hpp"

#include "Kyoto/FileSystem/IFSInterfaces.hpp"
#include "Kyoto/FileSystem/NFSUtility.hpp"

struct SManagerQuery {
  CFSId mId;
  bool mResult;
};

static bool CancelInDevice(IFSDevice& device, void* context) {
  SManagerQuery* query = static_cast< SManagerQuery* >(context);
  if (!device.IsPending(query->mId)) {
    return false;
  }
  query->mResult = device.Cancel(query->mId);
  return true;
}

static bool WaitForDevice(IFSDevice& device, void* context) {
  SManagerQuery* query = static_cast< SManagerQuery* >(context);
  if (!device.IsPending(query->mId)) {
    return false;
  }
  query->mResult = device.Wait(query->mId);
  return true;
}

static bool UpdateDevice(IFSDevice& device, void*) {
  device.Update();
  return false;
}

static bool FlushDevice(IFSDevice& device, void*) {
  device.Flush();
  return false;
}

static bool PrintDevice(IFSDevice& device, void*) {
  device.Print();
  return false;
}

static bool IsPendingInDevice(IFSDevice& device, void* context) {
  SManagerQuery* query = static_cast< SManagerQuery* >(context);
  if (!device.IsPending(query->mId)) {
    return false;
  }
  query->mResult = false;
  return true;
}

static bool CleanDevice(IFSDevice& device, void* completed) {
  device.Clean(*static_cast< CFSList* >(completed));
  return false;
}

static bool SuspendDevice(IFSDevice& device, void*) {
  device.Suspend();
  return false;
}

static bool ResumeDevice(IFSDevice& device, void*) {
  device.Resume();
  return false;
}

CFSManager::CFSManager() {}

void CFSManager::RunCommand(CFSCommand& command, IFSDevice& device) { device.Run(command); }

CFSId CFSManager::IssueRequest(CFSRequest& request, IFSDevice& device) {
  return device.Issue(request);
}

bool CFSManager::Cancel(const CFSId& id) {
  SManagerQuery query = {id, true};
  NFSUtility::iterate_devices(&CancelInDevice, &query);
  return query.mResult;
}

bool CFSManager::Wait(const CFSId& id) {
  SManagerQuery query = {id, true};
  NFSUtility::iterate_devices(&WaitForDevice, &query);
  return query.mResult;
}

void CFSManager::Update() { NFSUtility::iterate_devices(&UpdateDevice, nullptr); }

void CFSManager::Flush() { NFSUtility::iterate_devices(&FlushDevice, nullptr); }

void CFSManager::Print() const { NFSUtility::iterate_devices(&PrintDevice, nullptr); }

bool CFSManager::IsComplete(const CFSId& id) {
  SManagerQuery query = {id, true};
  NFSUtility::iterate_devices(&IsPendingInDevice, &query);
  return query.mResult;
}

void CFSManager::Clean(CFSList& completed) {
  NFSUtility::iterate_devices(&CleanDevice, &completed);
}

void CFSManager::Suspend() { NFSUtility::iterate_devices(&SuspendDevice, nullptr); }

void CFSManager::Resume() { NFSUtility::iterate_devices(&ResumeDevice, nullptr); }
