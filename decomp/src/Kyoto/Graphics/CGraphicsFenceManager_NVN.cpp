#include "Kyoto/Graphics/CGraphicsFenceManager_NVN.hpp"

#include "Kyoto/Graphics/NVNUtil.hpp"
#include "rstl/reserve_by_doubling.hpp"

CGraphicsFenceManager_NVN::CGraphicsFenceManager_NVN(NVNdevice& device, uint fencesPerBundle)
: mFencesPerBundle(fencesPerBundle) {
  AddFenceBundle(device);
}

CGraphicsFenceManager_NVN::~CGraphicsFenceManager_NVN() {
  for (CFenceBundle& bundle : mBundles) {
    bundle.FinalizeFences();
  }
}

void CGraphicsFenceManager_NVN::AddFenceBundle(NVNdevice& device) {
  rstl::reserve_by_doubling(mBundles, ulong(long(mBundles.size()) + 1), 1);
  CFenceBundle bundle(mFencesPerBundle);
  bundle.InitializeFences(device);
  mBundles.push_back(rstl::move(bundle));
}

void CGraphicsFenceManager_NVN::ExpandFenceStorage(NVNdevice& device, uint count) {
  for (uint added = 0; added < count; added += mFencesPerBundle) {
    AddFenceBundle(device);
  }
}

inline uint CGraphicsFenceManager_NVN::AllocFenceId() {
  for (int i = 0; i < mBundles.size(); ++i) {
    const uint id = mBundles[ulong(long(i))].AllocFenceId();
    if (id != CGraphicsHandleIndexer_NVN::kInvalidId) {
      return id + mFencesPerBundle * uint(i);
    }
  }
  return TFenceId::kInvalid;
}

uint CGraphicsFenceManager_NVN::AllocFenceIds(TFenceId* ids, uint count) {
  for (uint i = 0; i < count; ++i) {
    const uint id = AllocFenceId();
    if (id == TFenceId::kInvalid) {
      return i;
    }
    ids[i].mValue = id;
  }
  return count;
}

void CGraphicsFenceManager_NVN::FreeFenceIds(const TFenceId* ids, uint count) {
  for (uint i = 0; i < count; ++i) {
    mBundles[ulong(GetBundle(ids[i]))].FreeFenceId(GetIndex(ids[i]));
  }
}

void CGraphicsFenceManager_NVN::SubmitFences(NVNqueue& queue, const TFenceId* ids, uint count) {
  if (count != 0) {
    for (uint i = 0; i < count; ++i) {
      mBundles[ulong(GetBundle(ids[i]))].SubmitFence(queue, GetIndex(ids[i]));
    }
    pfnc_nvnQueueFlush(&queue);
  }
}

bool CGraphicsFenceManager_NVN::IsComplete(TFenceId id) const {
  return mBundles[ulong(GetBundle(id))].IsComplete(GetIndex(id));
}

CGraphicsFenceManager_NVN::CFenceBundle::CFenceBundle(uint count)
: mFences(ulong(count)), mIds(0, count), mSubmitted(ulong(count), false) {}

void CGraphicsFenceManager_NVN::CFenceBundle::InitializeFences(NVNdevice& device) {
  for (NVNsync& fence : mFences) {
    if (pfnc_nvnSyncInitialize(&fence, &device) == 0) {
      rs_nvn_error("Failed to initialize sync in CGraphicsFenceManager_NVN\n");
    }
  }
}

void CGraphicsFenceManager_NVN::CFenceBundle::FinalizeFences() {
  for (NVNsync& fence : mFences) {
    pfnc_nvnSyncFinalize(&fence);
  }
}

uint CGraphicsFenceManager_NVN::CFenceBundle::AllocFenceId() {
  const uint id = mIds.AllocId();
  if (id != CGraphicsHandleIndexer_NVN::kInvalidId) {
    mSubmitted.set(id, false);
  }
  return id;
}

void CGraphicsFenceManager_NVN::CFenceBundle::FreeFenceId(uint id) { mIds.FreeId(id); }

void CGraphicsFenceManager_NVN::CFenceBundle::SubmitFence(NVNqueue& queue, uint id) {
  pfnc_nvnQueueFenceSync(&queue, &mFences[id], 0, 1);
  mSubmitted.set(id, true);
}

bool CGraphicsFenceManager_NVN::CFenceBundle::IsComplete(uint id) const {
  return mSubmitted[id] && NVNUtil::is_sync_complete(mFences[id]);
}
