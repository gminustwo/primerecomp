#pragma once

#include "Kyoto/FileSystem/IFSInterfaces.hpp"
#include "Kyoto/Threads/CMutex.hpp"

// The requests a device has been given.
class CFSReqList {
public:
  CFSReqList();
  virtual ~CFSReqList();

  void Add(IFSRequest& request);
  // Whether the request is there; complete is only written when it is.
  bool Find(bool& complete, const CFSId& id) const;
  void Remove(CFSList& completed);

private:
  CFSList mRequests;
};
CHECK_SIZEOF(CFSReqList, 0x20);

class CFSReqListSimple : public CFSReqList, public IFSReqList {
public:
  CFSReqListSimple();

  void Add(IFSRequest& request) override;
  bool Find(bool& complete, const CFSId& id) const override;
  void Remove(CFSList& completed) override;
};
CHECK_SIZEOF(CFSReqListSimple, 0x28);

class CFSReqListProtected : public CFSReqList, public IFSReqList {
public:
  CFSReqListProtected();

  void Add(IFSRequest& request) override;
  bool Find(bool& complete, const CFSId& id) const override;
  void Remove(CFSList& completed) override;

private:
  mutable CMutex mMutex;
};
CHECK_SIZEOF(CFSReqListProtected, 0x48);
