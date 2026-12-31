#include "Kyoto/Occlusion/CQueryResults.hpp"
#include "rstl/algorithm.hpp"

namespace NOcclusion {

static const uint skInvalidKey = 0xffff0000;

CItemResults::CItemResults() : mUsage(0), mValid(false) {}

CItemResults::CItemResults(const CMetaData& meta, ESceneQueryUsage usage) : mUsage(0), mValid(false) {
  Initialize(meta, usage);
}

void CItemResults::Initialize(const CMetaData& meta, uint usage) {
  mUsage = usage;
  Destroy();
  const uchar areaCount = meta.GetAreaCount();
  const uint itemCount = meta.GetResultsItemCount();
  mVisibleIds.reserve(itemCount);
  mRanges.reserve(areaCount);
  mVisibleAreas.resize(areaCount, false);
  for (uchar i = 0; i < areaCount; ++i) {
    mRanges.emplace_back(meta.GetItemResultRanges(i));
  }
}

CItemResults::~CItemResults() {}

void CItemResults::Destroy() {
  mVisibleIds.clear();
  mVisibleAreas.clear();
  mRanges.clear();
  mUsage = 0;
  mValid = false;
}

bool CItemResults::RecordResults(const CMetaData& meta, const TIndexVector& objects, bool success) {
  if (!success) {
    mValid = false;
    mVisibleIds.clear();
    return false;
  }
  mVisibleIds.clear();
  mValid = !objects.empty();
  if (!mValid) {
    return false;
  }
  const CMetaData::TQueryDataIds& idsOfObjects = meta.GetQueryDataIdCache();
  for (TIndexVector::const_iterator it = objects.begin(); it != objects.end(); ++it) {
    const TIdVector& ids = idsOfObjects[ulong(long(*it))];
    mVisibleIds.insert_into(mVisibleIds.end(), ulong(long(ids.size())), ids.begin());
  }
  rstl::sort(mVisibleIds.begin(), mVisibleIds.end());
  mValid = UpdateRanges(meta.GetAreaMask());
  return mValid;
}

bool CItemResults::UpdateRanges(const TBits& areas) {
  ResetRanges(areas);
  if (mVisibleIds.empty()) {
    return false;
  }
  bool any = false;
  uint key = get_key(mVisibleIds[0]);
  const int count = mVisibleIds.size();
  int i = 0;
  while (key != skInvalidKey) {
    const uchar area = area_id(key);
    const uchar node = node_id(key);
    uint next = key;
    if (area != 0xff && areas[area]) {
      CNodeResultData::TRange& range = mRanges[area][node];
      range.first = uint(i);
      do {
        ++i;
        next = i < count ? get_key(mVisibleIds[ulong(long(i))]) : skInvalidKey;
      } while (next == key);
      range.second = uint(i);
      mVisibleAreas.set(area, true);
      any = true;
    } else {
      // The room isn't there (any more).
      while (area_id(key) == area_id(next)) {
        ++i;
        next = i < count ? get_key(mVisibleIds[ulong(long(i))]) : skInvalidKey;
      }
    }
    key = next;
  }
  return any;
}

bool CItemResults::RecordResults(const CMetaData& meta, const TVisibleIds& ids, bool success) {
  if (!success) {
    mValid = false;
    mVisibleIds.clear();
    return false;
  }
  mValid = !ids[0].empty() || !ids[1].empty();
  mVisibleIds.clear();
  if (!mValid) {
    return false;
  }
  mVisibleIds.resize_uninitialized(meta.GetResultsItemCount());
  const TIdVector::iterator end =
      rstl::set_union(ids[0].begin(), ids[0].end(), ids[1].begin(), ids[1].end(), mVisibleIds.begin());
  mVisibleIds.resize_uninitialized(ulong(end - mVisibleIds.begin()));
  mValid = UpdateRanges(meta.GetAreaMask());
  return mValid;
}

bool CItemResults::AreResultsValid() const { return mValid; }

void CItemResults::ResetRanges(const TBits& areas) {
  mVisibleAreas.fill(false);
  for (int i = 0; i < uchar(areas.size()); ++i) {
    if (areas[ulong(long(i))]) {
      CNodeResultData::TRanges& ranges = mRanges[ulong(long(i))];
      for (CNodeResultData::TRanges::iterator it = ranges.begin(); it != ranges.end(); ++it) {
        *it = CNodeResultData::TRange(0, 0);
      }
    }
  }
}

bool CItemResults::HasVisible(uchar area, uchar node) const {
  const CNodeResultData::TRange& range = mRanges[area][node];
  return range.second > range.first;
}

bool CItemResults::HasVisible(uint id) const {
  const uchar area = area_id(id);
  return HasVisible(area) && HasVisible(area, node_id(id));
}

bool CItemResults::HasVisible(uchar area) const { return mVisibleAreas[area]; }

bool CItemResults::SetVisibleItems(uchar area, uchar node, const CNodeResultData::TRange& range, TBits& bits) const {
  if (!HasVisible(area, node)) {
    return false;
  }
  const CNodeResultData::TRange& visible = mRanges[area][node];
  for (ulong i = visible.first; i < visible.second; ++i) {
    bits.set(range.first + item_id(mVisibleIds[i]), true);
  }
  return true;
}

const uint* CItemResults::GetVisibleResults(const SOcclusionIds& ids) const {
  return mVisibleIds.data() + mRanges[ids.mAreaId][ids.mNodeId].first;
}

const uint* CItemResults::GetVisibleResults(const SOcclusionIds& ids, uint which) const {
  return GetVisibleResults(ids);
}

CQueryResults::CQueryResults() : mValid(false) {}

CQueryResults::~CQueryResults() {}

void CQueryResults::Initialize(const rstl::rc_ptr< CMetaData >& meta, uint usage) {
  mValid = meta && meta->IsValid();
  if (!mValid) {
    return;
  }
  if (mMetaData != meta) {
    mMetaData = meta;
    mItems.Initialize(*mMetaData, usage);
  }
  mBitCount = mMetaData->GetResultsBitCount();
  mValid = mBitCount != 0 && mMetaData->GetAreaCount() != 0;
  if (mValid) {
    mAreaMask = mMetaData->GetAreaMask();
    mBits.clear();
    mBits.resize(mBitCount, false);
  }
}

void CQueryResults::ProcessItemResults(const CMetaData& meta) {
  const uchar areaCount = meta.GetAreaCount();
  for (uchar area = 0; area < areaCount; ++area) {
    if (mAreaMask[area] && mItems.HasVisible(area)) {
      const uchar nodeCount = meta.GetNodeCount(area);
      for (uchar node = 0; node < nodeCount; ++node) {
        if (mItems.HasVisible(area, node)) {
          mItems.SetVisibleItems(area, node, mMetaData->GetNodeBitRange(area, node), mBits);
        }
      }
    }
  }
}

bool CQueryResults::RecordResults(const TIndexVector& objects, bool success) {
  if (mValid && mItems.RecordResults(*mMetaData, objects, success)) {
    ProcessItemResults(*mMetaData);
    return true;
  }
  return false;
}

bool CQueryResults::RecordResults(const TVisibleIds& ids, bool success) {
  if (mValid && mItems.RecordResults(*mMetaData, ids, success)) {
    ProcessItemResults(*mMetaData);
    return true;
  }
  return false;
}

bool CQueryResults::AreaResults(uchar area) const { return mValid && area_valid(area) && mMetaData->AreaLoaded(area); }

bool CQueryResults::NodeResults(uchar area, uchar node) const {
  return AreaResults(area) && mItems.HasVisible(area, node);
}

bool CQueryResults::IsVisible(const SOcclusionIds& ids) const { return mBits[mMetaData->GetNodeBitIndex(ids)]; }

bool CQueryResults::IsVisible(const SOcclusionIds& ids, uint which) const {
  const uint index = mMetaData->GetNodeBitIndex(ids);
  return mBits[(which == 0 ? 0 : mBitCount * which) + index];
}

bool CQueryResults::IsVisible(uint id) const { return IsVisible(SOcclusionIds(id)); }

bool CQueryResults::IsVisible(uint id, uint which) const { return IsVisible(SOcclusionIds(id), which); }

bool CQueryResults::HasVisibleResults(const SOcclusionIds& ids) const {
  return mItems.HasVisible(ids.mAreaId, ids.mNodeId);
}

bool CQueryResults::IsValid() const { return mValid; }

const uchar* CQueryResults::GetBitResults(uchar area, uchar node) const {
  return mMetaData->GetBitResultsAlias(area, node, mBits.words());
}

const uchar* CQueryResults::GetBitResults(uchar area, uchar node, uint which) const {
  return mMetaData->GetBitResultsAlias(area, node, mBits.words(), which);
}

const uint* CQueryResults::GetVisibleResults(uint id) const { return mItems.GetVisibleResults(SOcclusionIds(id)); }

const uint* CQueryResults::GetVisibleResults(uint id, uint which) const {
  return mItems.GetVisibleResults(SOcclusionIds(id), which);
}

} // namespace NOcclusion
