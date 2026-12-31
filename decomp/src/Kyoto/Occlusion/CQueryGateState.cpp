#include "Kyoto/Occlusion/CQueryGateState.hpp"

namespace NOcclusion {

CCachedGateData::CCachedGateData(const COcclusionQueryData& queryData) : mGateCount(0), mVersion(uint(-1), uint(-1)) {
  if (queryData.IsValid()) {
    const int count = queryData.GetGateCount();
    if (count > 0) {
      mMemory.resize_uninitialized(ulong(long(queryData.GetGateStateSize())));
      if (mImpl) {
        mGateCount = count;
      }
    }
  }
}

bool CCachedGateData::IsValid() const { return (mGateCount <= 0 || !mMemory.empty()) && mImpl; }

bool CCachedGateData::HasData() const { return mGateCount > 0; }

void CCachedGateData::SetGateState(int index, EGateState state) {}

bool CCachedGateData::VersionChanged(const TDataVersion& version) const {
  return version.second != mVersion.second || version.first != mVersion.first;
}

void CCachedGateData::SetVersion(const TDataVersion& version) { mVersion = version; }

const TDataVersion& CCachedGateData::GetVersion() const { return mVersion; }

uchar* CCachedGateData::GetImplPtr() const { return mImpl.get(); }

CQueryGateState::CQueryGateState() : mGateCount(0), mVersion(uint(-1), uint(-1)) {}

bool CQueryGateState::IsValid() const { return mGateCount > 0; }

int CQueryGateState::GetGateCount() const { return mGateCount; }

bool CQueryGateState::HasUpdates() const { return HasNewAreaData() || HasGateUpdates(); }

bool CQueryGateState::HasNewAreaData() const { return !mNewAreas.empty(); }

bool CQueryGateState::HasGateUpdates() const { return !mUpdates.empty(); }

void CQueryGateState::Clear() {
  mGateCount = 0;
  mVersion = TDataVersion(uint(-1), uint(-1));
  mAreas.clear();
  mNewAreas.clear();
  mUpdates.clear();
}

// The count is 0 here, so the room isn't added: that is how the game is.
void CQueryGateState::NewResource(uchar area, const CObjectId& id, const COcclusionData& data) {
  Clear();
  const uchar areaCount = data.GetAreaCount();
  const int gateCount = data.GetMaxGateCount();
  if (areaCount != 0 && gateCount > 0) {
    mAreas.resize(areaCount, rstl::ncrc_ptr< CGateStates >());
    mNewAreas.reserve(areaCount);
    mUpdates.reserve(ulong(long(gateCount)));
    mVersion = TDataVersion(id.GetHashValue(), 0);
    AppendArea(area, data);
  }
}

void CQueryGateState::AppendArea(uchar area, const COcclusionData& data) {
  if (!IsValid()) {
    return;
  }
  const ushort count = data.GetAreaGateCount(area);
  if (count != 0) {
    mGateCount += count;
    mAreas[area] = rstl::make_ncrc_ptr< CGateStates >(area, count);
  }
}

void CQueryGateState::PostLoadAreaUpdate(uchar area) {
  if (IsValid() && mAreas[area]) {
    mNewAreas.push_back(area);
  }
}

void CQueryGateState::RemoveArea(uchar area) {
  if (IsValid() && mAreas[area]) {
    if (mAreas[area]->GetGateCount() > 0) {
      mGateCount -= mAreas[area]->GetGateCount();
    }
    mAreas[area] = rstl::ncrc_ptr< CGateStates >();
  }
}

int CQueryGateState::CGateStates::GetGateCount() const { return mStates.size(); }

void CQueryGateState::RegisterGate(uint id, EGateState state) {
  if (IsValid()) {
    CGateStates* const states = mAreas[area_id(id)].get();
    if (states != nullptr) {
      states->RegisterGate(id, state);
    }
  }
}

void CQueryGateState::CGateStates::RegisterGate(uint id, EGateState state) {
  if (mStates.find_sorted(id) == nullptr) {
    mStates.insert_sorted(static_cast< const uint& >(id), static_cast< const EGateState& >(state));
  }
}

void CQueryGateState::SetGateState(uint id, EGateState state) {
  if (IsValid()) {
    CGateStates* const states = mAreas[area_id(id)].get();
    if (states != nullptr) {
      states->SetGateState(id, state);
      mUpdates.push_back(rstl::pair< uint, EGateState >(id, state));
    }
  }
}

bool CQueryGateState::CGateStates::SetGateState(uint id, EGateState state) {
  EGateState* const current = mStates.find_sorted(id);
  if (current == nullptr || *current == state) {
    return false;
  }
  *current = state;
  return true;
}

bool CQueryGateState::UpdateCachedGateStates(const COcclusionQueryData& queryData, CCachedGateData& cache) {
  if (!IsValid()) {
    return false;
  }
  bool updated = false;
  if (HasNewAreaData()) {
    for (rstl::vector< uchar, TAllocator >::const_iterator it = mNewAreas.begin(); it != mNewAreas.end(); ++it) {
      if (mAreas[*it]) {
        for (int i = 0; i < mAreas[*it]->GetGateCount(); ++i) {
          cache.SetGateState(queryData.FindGateIndex(mAreas[*it]->GetGateKey(i)), mAreas[*it]->GetGateState(i));
        }
      }
    }
    mNewAreas.clear();
    updated = true;
  }
  if (HasGateUpdates()) {
    for (auto it = mUpdates.begin(); it != mUpdates.end(); ++it) {
      cache.SetGateState(queryData.FindGateIndex(it->first), it->second);
    }
    mUpdates.clear();
    updated = true;
  }
  if (updated) {
    ++mVersion.second;
    cache.SetVersion(mVersion);
  }
  return updated;
}

uint CQueryGateState::CGateStates::GetGateKey(int index) const { return mStates.keys()[ulong(long(index))]; }

EGateState CQueryGateState::CGateStates::GetGateState(int index) const {
  return mStates.values()[ulong(long(index))];
}

CQueryGateState::CGateStates::CGateStates(uchar area, int count) : mAreaId(area) {
  if (count != 0) {
    mStates.reserve(ulong(long(count)));
  }
}

uchar CQueryGateState::CGateStates::GetAreaId() const { return mAreaId; }

bool CQueryGateState::CGateStates::IsValid() const { return !mStates.empty(); }

EGateState CQueryGateState::CGateStates::FindGateState(uint id) const {
  const EGateState* const state = mStates.find_sorted(id);
  return state != nullptr ? *state : kGS_Invalid;
}

} // namespace NOcclusion
