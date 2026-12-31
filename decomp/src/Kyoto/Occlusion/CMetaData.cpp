#include "Kyoto/Occlusion/CMetaData.hpp"
#include "rstl/algorithm.hpp"

namespace NOcclusion {

CMetaData::CMetaData(ESceneQueryUsage usage, const rstl::rc_ptr< COcclusionQueryData >& queryData,
                     const COcclusionData& data, const TBits& areas)
: mQueryScene(usage)
, mVisibleQueryType(data.GetVisibleQueryType())
, mAreaMask(areas)
, mAreaCount(data.GetAreaCount())
, mResultCounts(0, 0)
, mQueryDataIdCount(0)
, mTomeIdCount(0)
, mVersion(uint(-1), uint(-1))
, mValid(false)
, mSharedIds(false)
, mGameThreadData(false) {
  if (data.IsValid(usage) && queryData && queryData->IsValid()) {
    mVersion = TDataVersion(queryData->GetVersion().first, 0);
    mValid = UpdateOcclusionIdMeta(data);
    if (mValid) {
      mValid = UpdateQueryDataIdMeta(queryData);
    }
  }
}

bool CMetaData::UpdateOcclusionIdMeta(const COcclusionData& data) {
  mNodeResults.clear();
  mResultCounts = CNodeResultData::TRange(0, 0);
  mGameThreadData = !is_shared_scene(data.GetQueryDataType());
  if (data.IsValid(mQueryScene)) {
    mNodeResults.reserve(mAreaCount);
    for (int i = 0; i < mAreaCount; ++i) {
      mNodeResults.push_back(data.GetNodeResultsData(mQueryScene, uchar(i)));
      mNodeResults.back().ApplyAreaOffsets(mResultCounts);
      const CNodeResultData::TRange& counts = mNodeResults.back().GetResultCounts();
      mResultCounts.first += counts.first;
      mResultCounts.second += counts.second;
    }
  }
  return mResultCounts.first != 0 && mResultCounts.second != 0;
}

bool CMetaData::UpdateQueryDataIdMeta(const rstl::rc_ptr< COcclusionQueryData >& queryData) {
  mQueryDataIds.clear();
  mQueryDataIdCount = 0;
  mTomeIdCount = 0;
  if (!queryData) {
    return false;
  }
  mTomeIdCount = queryData->GetObjectCount();
  if (mTomeIdCount < 1) {
    return false;
  }
  mQueryDataIds.resize(ulong(long(mTomeIdCount)), TIdVector());
  for (int i = 0; i < mTomeIdCount; ++i) {
    TIdVector ids;
    const int count = queryData->GetOcclusionIds(i, ids);
    mQueryDataIdCount += count;
    ids.resize_uninitialized(ulong(long(count)));
    queryData->GetOcclusionIds(i, ids);
    if (ids.size() > 1) {
      rstl::sort(ids.begin(), ids.end());
    }
    mQueryDataIds[ulong(long(i))] = rstl::move(ids);
  }
  mSharedIds = mQueryDataIdCount > mTomeIdCount;
  return mTomeIdCount > 0 && mQueryDataIdCount > 0 && mQueryDataIdCount >= mTomeIdCount;
}

void CMetaData::UpdateAreaMask(const TBits& areas) {
  mAreaMask = areas;
  ++mVersion.second;
  if (!HasActiveAreas(mAreaMask)) {
    Clear();
  }
}

bool CMetaData::HasActiveAreas(const TBits& areas) const { return areas.any(); }

void CMetaData::Clear() {
  mAreaMask.clear();
  mAreaCount = 0;
  mNodeResults.clear();
  mResultCounts = CNodeResultData::TRange(0, 0);
  mQueryDataIdCount = 0;
  mTomeIdCount = 0;
  mQueryDataIds.clear();
  mVersion = TDataVersion(uint(-1), uint(-1));
  mValid = false;
  mSharedIds = false;
}

bool CMetaData::IsValid() const { return mValid; }

bool CMetaData::HasGameThreadData() const { return mGameThreadData; }

ESceneQueryUsage CMetaData::GetQueryScene() const { return mQueryScene; }

EVisibilityQueryType CMetaData::GetVisibleQueryType() const { return mVisibleQueryType; }

const TDataVersion& CMetaData::GetVersion() const { return mVersion; }

bool CMetaData::VersionChanged(const TDataVersion& version) const {
  return version.second != mVersion.second || version.first != mVersion.first;
}

uchar CMetaData::GetAreaCount() const { return mAreaCount; }

int CMetaData::GetTomeIdCount() const { return mTomeIdCount; }

const TBits& CMetaData::GetAreaMask() const { return mAreaMask; }

bool CMetaData::AreaLoaded(uchar area) const { return mAreaMask[area]; }

const CMetaData::TQueryDataIds& CMetaData::GetQueryDataIdCache() const { return mQueryDataIds; }

const uchar* CMetaData::GetBitResultsAlias(uchar area, uchar node,
                                           const rstl::vector< uchar, TAllocator >& bits) const {
  return bits.data() + mNodeResults[area].GetByteRange(node).first;
}

const uchar* CMetaData::GetBitResultsAlias(uchar area, uchar node, const rstl::vector< uchar, TAllocator >& bits,
                                           uint which) const {
  const uint offset = which == 0 ? 0 : mResultCounts.second * which;
  return bits.data() + (mNodeResults[area].GetByteRange(node).first + offset);
}

const CNodeResultData::TRanges& CMetaData::GetItemResultRanges(uchar area) const {
  return mNodeResults[area].GetItemRanges();
}

uint CMetaData::GetResultsItemCount() const { return mResultCounts.first; }

uint CMetaData::GetResultsByteCount() const { return mResultCounts.second; }

uint CMetaData::GetResultsBitCount() const { return mResultCounts.second * 8; }

uchar CMetaData::GetNodeCount(const uchar& area) const { return uchar(mNodeResults[area].GetNodeCount()); }

CNodeResultData::TRange CMetaData::GetNodeBitRange(uchar area, uchar node) const {
  const CNodeResultData::TRange& range = mNodeResults[area].GetByteRange(node);
  return CNodeResultData::TRange(range.first * 8, range.second * 8);
}

uint CMetaData::GetNodeBitIndex(const SOcclusionIds& ids) const {
  return mNodeResults[ids.mAreaId].GetByteRange(ids.mNodeId).first * 8 + ids.mItemId;
}

uint CMetaData::GetNodeBitIndex(const SOcclusionIds& ids, uint which) const {
  const uint offset = which == 0 ? 0 : mResultCounts.first * which;
  return offset + mNodeResults[ids.mAreaId].GetByteRange(ids.mNodeId).first * 8 + ids.mItemId;
}

} // namespace NOcclusion
