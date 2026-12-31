#include "Kyoto/Occlusion/CCachedQueryData.hpp"

namespace NOcclusion {

CCachedQueryData::CCachedQueryData() : mUsage(kSQU_Invalid) {}

inline void CCachedQueryData::Append(const CQueryDataState& state, const COcclusionData& data) {
  const TIndexVector& appends = state.GetAppends(kRU_QueryData);
  for (TIndexVector::const_iterator it = appends.begin(); it != appends.end(); ++it) {
    const CQueryData& queryData = data.GetQueryData(mUsage, *it);
    if (queryData.GetSize() != 0) {
      mData.emplace_back(rstl::make_rc_ptr< CQueryData >(queryData));
    }
  }
}

CCachedQueryData::CCachedQueryData(ESceneQueryUsage usage, const CQueryDataState& state, const COcclusionData& data)
: mUsage(usage) {
  if (data.IsValid(usage) && state.IsDirty(kRU_QueryData, kRS_Added)) {
    mData.reserve(ulong(long(state.GetAppendCount(kRU_QueryData))));
    Append(state, data);
  }
}

CCachedQueryData::CCachedQueryData(ESceneQueryUsage usage, const CQueryDataState& state, const COcclusionData& data,
                                   const CCachedQueryData& old)
: mUsage(usage) {
  if (!data.IsValid(usage)) {
    return;
  }
  const int added = state.GetAppendCount(kRU_QueryData);
  const int removed = state.GetRemoveCount(kRU_QueryData);
  mData.reserve(ulong(long(old.GetCachedCount() - removed + added)));
  if (removed > 0) {
    const TBits& needed = state.GetResourceIndexMask(kRU_QueryData);
    for (TData::const_iterator it = old.mData.begin(); it != old.mData.end(); ++it) {
      if (needed[ulong(long((*it)->GetResourceIndex()))]) {
        mData.push_back(*it);
      }
    }
  } else {
    mData = old.mData;
  }
  if (added > 0) {
    Append(state, data);
  }
}

int CCachedQueryData::GetCachedCount() const { return mData.size(); }

const CCachedQueryData::TData& CCachedQueryData::GetCachedData() const { return mData; }

bool CCachedQueryData::IsValid() const { return !mData.empty(); }

uchar* CCachedQueryData::GetUniqueImplPtr(int index) const { return nullptr; }

void CCachedQueryData::GetUniqueImplPtrs(TImplPtrs& out) const {
  out.clear();
  out.reserve(ulong(long(mData.size())));
}

} // namespace NOcclusion
