#include "Kyoto/Occlusion/CQueryDataState.hpp"
#include "Kyoto/Occlusion/COcclusionData.hpp"

namespace NOcclusion {

CQueryDataState::CResourceDataTracker::CResourceDataTracker()
: mVersion(uint(-1), uint(-1)), mRemovedCount(0) {}

void CQueryDataState::CResourceDataTracker::Initialize(const TDataVersion& version, int count) {
  Clear();
  mVersion = version;
  if (count != 0) {
    mRemovedCount = 0;
    mIndexMask.resize(ulong(long(count)), false);
    mUseCounts.resize(ulong(long(count)));
    mAdds.reserve(ulong(long(count)));
  }
}

void CQueryDataState::CResourceDataTracker::UpdateResourceState(int index, EResourceState state) {
  switch (state) {
  case kRS_Added:
    if (!mIndexMask[ulong(long(index))]) {
      mAdds.push_back(index);
      mIndexMask.set(ulong(long(index)), true);
      mStateMask.Set(kRS_Added, true);
    }
    ++mUseCounts[ulong(long(index))];
    break;
  case kRS_Removed:
    if (mUseCounts[ulong(long(index))] > 0 && --mUseCounts[ulong(long(index))] == 0) {
      mIndexMask.set(ulong(long(index)), false);
      mStateMask.Set(kRS_Removed, true);
      ++mRemovedCount;
    }
    break;
  default:
    break;
  }
}

void CQueryDataState::CResourceDataTracker::UpdateVersion() {
  if (IsDirty()) {
    ++mVersion.second;
  }
}

void CQueryDataState::CResourceDataTracker::ResetDeltas() {
  mStateMask = TStateMask();
  mRemovedCount = 0;
  mAdds.clear();
}

const TBits& CQueryDataState::CResourceDataTracker::GetResourceIndexMask() const { return mIndexMask; }

const CQueryDataState::CResourceDataTracker::TStateMask&
CQueryDataState::CResourceDataTracker::GetResourceStateMask() const {
  return mStateMask;
}

bool CQueryDataState::CResourceDataTracker::IsDirty() const { return mStateMask.GetBits() != 0; }

bool CQueryDataState::CResourceDataTracker::IsDirty(EResourceState state) const { return mStateMask.Has(state); }

const TDataVersion& CQueryDataState::CResourceDataTracker::GetCurrentVersion() const { return mVersion; }

const TIndexVector& CQueryDataState::CResourceDataTracker::GetResourceIndexAdds() const { return mAdds; }

int CQueryDataState::CResourceDataTracker::GetAppendedIndexCount() const { return mAdds.size(); }

int CQueryDataState::CResourceDataTracker::GetRemovedIndexCount() const { return mRemovedCount; }

CQueryDataState::CQueryDataState() : mValid(false), mAreaId(0xff), mTrackers(2) {}

CQueryDataState::~CQueryDataState() {}

void CQueryDataState::NewResource(ESceneQueryUsage usage, uchar area, CObjectId id, const COcclusionData& data) {
  Clear();
  mAreaId = area;
  if (data.IsValid(usage)) {
    const TDataVersion version(id.GetHashValue(), 0);
    mTrackers[kRU_Areas].Initialize(version, data.GetAreaCount());
    mTrackers[kRU_QueryData].Initialize(version, data.GetQueryDataCount(usage));
    AppendArea(usage, area, data);
    mValid = true;
  }
}

void CQueryDataState::Clear() {
  mValid = false;
  mAreaId = 0xff;
  mTrackers[kRU_Areas].Clear();
  mTrackers[kRU_QueryData].Clear();
}

bool CQueryDataState::Update() {
  mTrackers[kRU_Areas].UpdateVersion();
  mTrackers[kRU_QueryData].UpdateVersion();
  return mTrackers[kRU_Areas].IsDirty() || mTrackers[kRU_QueryData].IsDirty();
}

bool CQueryDataState::IsDirty(EResourceUpdate update) const { return mTrackers[update].IsDirty(); }

void CQueryDataState::ResetDeltas() {
  for (CResourceDataTracker& tracker : mTrackers) {
    tracker.ResetDeltas();
  }
}

bool CQueryDataState::IsDirty() const {
  for (const CResourceDataTracker& tracker : mTrackers) {
    if (tracker.IsDirty()) {
      return true;
    }
  }
  return false;
}

bool CQueryDataState::IsDirty(EResourceUpdate update, EResourceState state) const {
  return mTrackers[update].IsDirty(state);
}

int CQueryDataState::GetAppendCount(EResourceUpdate update) const {
  return mTrackers[update].GetAppendedIndexCount();
}

const TIndexVector& CQueryDataState::GetAppends(EResourceUpdate update) const {
  return mTrackers[update].GetResourceIndexAdds();
}

int CQueryDataState::GetRemoveCount(EResourceUpdate update) const { return mTrackers[update].GetRemovedIndexCount(); }

const TBits& CQueryDataState::GetResourceIndexMask(EResourceUpdate update) const {
  return mTrackers[update].GetResourceIndexMask();
}

const TDataVersion& CQueryDataState::GetDataVersion(EResourceUpdate update) const {
  return mTrackers[update].GetCurrentVersion();
}

bool CQueryDataState::IsValid() const { return mValid; }

} // namespace NOcclusion
