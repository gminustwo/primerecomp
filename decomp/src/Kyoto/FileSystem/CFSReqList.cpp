#include "Kyoto/FileSystem/CFSReqList.hpp"

#include "Kyoto/FileSystem/CFSId.hpp"

struct SFindRequest {
  CFSId mId;
  bool mComplete;
};

static bool FindRequest(const IFSNode& node, const void* context) {
  const IFSRequest& request = static_cast< const IFSRequest& >(node);
  SFindRequest* find = static_cast< SFindRequest* >(const_cast< void* >(context));
  find->mComplete = request.IsComplete();
  return request.Compare(find->mId);
}

static bool IsRequestComplete(const IFSNode& node, const void* context) {
  return static_cast< const IFSRequest& >(node).IsComplete();
}

CFSReqList::CFSReqList() {}

CFSReqList::~CFSReqList() {}

void CFSReqList::Add(IFSRequest& request) { mRequests.PushBack(request); }

bool CFSReqList::Find(bool& complete, const CFSId& id) const {
  const SFindRequest find = {id, false};
  if (!mRequests.FindIf(&FindRequest, &find)) {
    return false;
  }
  complete = find.mComplete;
  return true;
}

void CFSReqList::Remove(CFSList& completed) {
  mRequests.RemoveIf(completed, &IsRequestComplete, nullptr);
}

CFSReqListSimple::CFSReqListSimple() {}

void CFSReqListSimple::Add(IFSRequest& request) { CFSReqList::Add(request); }

bool CFSReqListSimple::Find(bool& complete, const CFSId& id) const {
  return CFSReqList::Find(complete, id);
}

void CFSReqListSimple::Remove(CFSList& completed) { CFSReqList::Remove(completed); }

CFSReqListProtected::CFSReqListProtected() : mMutex(CMutex::kR_Yes) {}

void CFSReqListProtected::Add(IFSRequest& request) {
  mMutex.Lock();
  CFSReqList::Add(request);
  mMutex.Unlock();
}

bool CFSReqListProtected::Find(bool& complete, const CFSId& id) const {
  mMutex.Lock();
  const bool found = CFSReqList::Find(complete, id);
  mMutex.Unlock();
  return found;
}

void CFSReqListProtected::Remove(CFSList& completed) {
  mMutex.Lock();
  CFSReqList::Remove(completed);
  mMutex.Unlock();
}
