#include "Kyoto/Occlusion/COcclusionData.hpp"

namespace NOcclusion {

const COcclusionData COcclusionData::skInvalidOcclusionData;
const CQueryData COcclusionData::skInvalidQueryData;

COcclusionData::~COcclusionData() {}

CNodeData::CNodeData() : mNodes(kNT_Count) {}

CNodeData::CNodeData(CInputStream& in) : mNodes(in) {}

void CNodeData::AddNode(const CGuid& guid, uchar node, ushort item) {
  TNodes& nodes = mNodes[node_type(node)];
  if (uint(nodes.size() + 1) > uint(nodes.capacity())) {
    nodes.reserve(ulong(long(nodes.capacity() + 1)));
  }
  nodes.push_back(rstl::pair< CGuid, uint >(guid, make_query_id(node, item)));
}

void CNodeData::Update(uchar area) {
  for (int i = 0; i < kNT_Count; ++i) {
    TNodes& nodes = mNodes[i];
    for (TNodes::iterator it = nodes.begin(); it != nodes.end(); ++it) {
      it->second = set_area_id(it->second, area);
    }
  }
}

void CNodeData::PutTo(COutputStream& out) const { mNodes.PutTo(out); }

bool CNodeData::HasData() const {
  uint count = 0;
  for (uchar i = 0; i < GetNodeCount(); ++i) {
    count += GetNodeItemCount(i);
  }
  return count != 0;
}

uchar CNodeData::GetNodeCount() const { return uchar(mNodes[kNT_Shared].size() + kNT_Shared); }

uint CNodeData::GetItemCount() const {
  uint count = 0;
  for (uchar i = 0; i < GetNodeCount(); ++i) {
    count += GetNodeItemCount(i);
  }
  return count;
}

ushort CNodeData::GetNodeItemCount(uchar node) const {
  const SNodeDesc& desc = get_node_desc(node);
  const ENodeType type = node_type(node);
  if (type == kNT_Invalid) {
    return 0;
  }
  if (desc.mCount == SNodeDesc::kC_Shared) {
    return item_id(mNodes[type][shared_node_index(type, node)].second);
  }
  return ushort(desc.mResults * mNodes[type].size());
}

uint CNodeData::GetOcclusionId(const CGuid& guid, ENodeType type) const {
  const TNodes& nodes = mNodes[type];
  TNodes::const_iterator it = nodes.begin();
  for (; it != nodes.end(); ++it) {
    if (it->first == guid) {
      break;
    }
  }
  return it == nodes.end() ? uint(-1) : it->second;
}

const CNodeData::TNodesByType& CNodeData::GetKeyNodeTypeIds() const { return mNodes; }

static bool AreEqual(const CNodeData::TNodes& a, const CNodeData::TNodes& b) {
  if (a.size() != b.size()) {
    return false;
  }
  CNodeData::TNodes::const_iterator it = a.begin();
  for (CNodeData::TNodes::const_iterator other = b.begin(); it != a.end() && *it == *other; ++it) {
    ++other;
  }
  return it == a.end();
}

static bool AreEqual(const CNodeData::TNodesByType& a, const CNodeData::TNodesByType& b) {
  if (a.size() != b.size()) {
    return false;
  }
  const CNodeData::TNodes* it = a.begin();
  for (const CNodeData::TNodes* other = b.begin(); it != a.end() && AreEqual(*it, *other); ++it) {
    ++other;
  }
  return it == a.end();
}

bool CNodeData::operator!=(const CNodeData& other) const { return !AreEqual(mNodes, other.mNodes); }

bool CNodeData::operator==(const CNodeData& other) const { return AreEqual(mNodes, other.mNodes); }

CNodeResultData::CNodeResultData() : mCounts(0, 0) {}

CNodeResultData::CNodeResultData(CInputStream& in) : mItemRanges(in), mByteRanges(in), mCounts(in) {}

void CNodeResultData::PutTo(COutputStream& out) const {
  mItemRanges.PutTo(out);
  mByteRanges.PutTo(out);
  mCounts.PutTo(out);
}

void CNodeResultData::InitRanges(const CNodeData& nodes, ESceneQueryUsage usage, EQueryDataUsage data) {
  const uchar count = nodes.GetNodeCount();
  mItemRanges.clear();
  mItemRanges.reserve(count);
  mByteRanges.clear();
  mByteRanges.reserve(count);
  mCounts = TRange(0, 0);
  TRange range(0, 0);
  for (uchar i = 0; i < count; ++i) {
    const bool managed = node_managed_by(i, data, usage);
    mCounts.first += range.first;
    mCounts.second += range.second;
    const ushort items = managed ? nodes.GetNodeItemCount(i) : ushort(0);
    range.first = items;
    range.second = (uint(items) + 7) / 8;
    mItemRanges.push_back(TRange(mCounts.first, range.first));
    mByteRanges.push_back(TRange(mCounts.second, range.second));
  }
  mCounts.first += range.first;
  mCounts.second += range.second;
}

void CNodeResultData::ApplyAreaOffsets(const TRange& offsets) {
  for (uchar i = 0; i < uchar(GetNodeCount()); ++i) {
    mItemRanges[i].first += offsets.first;
    mByteRanges[i].first += offsets.second;
  }
}

uint CNodeResultData::GetNodeCount() const { return uint(mItemRanges.size()); }

const CNodeResultData::TRange& CNodeResultData::GetResultCounts() const { return mCounts; }

const CNodeResultData::TRange& CNodeResultData::GetItemRange(const uchar& node) const { return mItemRanges[node]; }

const CNodeResultData::TRange& CNodeResultData::GetByteRange(const uchar& node) const { return mByteRanges[node]; }

const CNodeResultData::TRanges& CNodeResultData::GetItemRanges() const { return mItemRanges; }

const CNodeResultData::TRanges& CNodeResultData::GetByteRanges() const { return mByteRanges; }

CQueryData::CQueryData() : mResourceIndex(-1) {}

CQueryData::CQueryData(int index, TDataStream&& stream) : mResourceIndex(index), mStream(rstl::move(stream)) {}

CQueryData::CQueryData(CInputStream& in) : mResourceIndex(in.ReadInt32()), mStream(in) {}

void CQueryData::PutTo(COutputStream& out) const {
  out.WriteInt32(mResourceIndex);
  mStream.PutTo(out);
}

int CQueryData::GetResourceIndex() const { return mResourceIndex; }

int CQueryData::GetSize() const { return mStream.size(); }

const uchar* CQueryData::GetData() const { return mStream.data(); }

const TDataStream& CQueryData::GetStream() const { return mStream; }

CRoomData::CRoomData() : mAreaId(0), mGateCount(0), mNodeResults(kSQU_Count) {}

CRoomData::CRoomData(const CRoomData& other)
: mAreaId(other.mAreaId)
, mGateCount(other.mGateCount)
, mTomeIds(other.mTomeIds)
, mNodeData(other.mNodeData)
, mNodeResults(other.mNodeResults) {
  mNodeData.Update(mAreaId);
}

CRoomData::CRoomData(CInputStream& in)
: mAreaId(in.ReadUint8()), mGateCount(in.ReadUint16()), mTomeIds(in), mNodeData(in), mNodeResults(in) {}

void CRoomData::PutTo(COutputStream& out) const {
  out.WriteUint8(mAreaId);
  out.WriteUint16(mGateCount);
  mTomeIds.PutTo(out);
  mNodeData.PutTo(out);
  mNodeResults.PutTo(out);
}

uint CRoomData::GetOcclusionId(CGuid guid, ENodeType type) const { return mNodeData.GetOcclusionId(guid, type); }

void CRoomData::SetAreaId(uchar area) { mAreaId = area; }

uchar CRoomData::GetAreaId() const { return mAreaId; }

void CRoomData::SetGateCount(ushort count) { mGateCount = count; }

ushort CRoomData::GetGateCount() const { return mGateCount; }

void CRoomData::SetTomeIds(const TIdVector& ids) { mTomeIds = ids; }

const TIdVector& CRoomData::GetTomeIds() const { return mTomeIds; }

int CRoomData::GetTomeIdCount() const { return mTomeIds.size(); }

const CNodeResultData& CRoomData::GetNodeResultsData(ESceneQueryUsage usage) const { return mNodeResults[usage]; }

void CRoomData::SetNodeData(const CNodeData& nodes, uchar area, ESceneQueryUsage usage, EQueryDataUsage data) {
  mNodeData = nodes;
  mNodeData.Update(area);
  mNodeResults[usage].InitRanges(mNodeData, usage, data);
}

const CNodeData& CRoomData::GetNodeData() const { return mNodeData; }

COcclusionData::COcclusionData()
: mQueryData(kSQU_Count)
, mQueryDataType(kQDU_Invalid)
, mVisibleQueryType(kVQT_Invalid)
, mMaxAreaQueryDataCount(0) {}

COcclusionData::COcclusionData(int areaCount, int queryDataCount, EQueryDataUsage usage, EVisibilityQueryType type)
: mQueryData(kSQU_Count), mQueryDataType(usage), mVisibleQueryType(type), mMaxAreaQueryDataCount(0) {
  if (areaCount > 0) {
    mAreas.reserve(areaCount);
    mAreas.clear();
  }
  if (queryDataCount > 0) {
    mQueryData[kSQU_Scene].reserve(queryDataCount);
    mQueryData[kSQU_Scene].clear();
    if (mQueryDataType == kQDU_Separate) {
      mQueryData[kSQU_Game].reserve(queryDataCount);
      mQueryData[kSQU_Game].clear();
    }
  }
}

COcclusionData::COcclusionData(CInputStream& in)
: mAreas(in)
, mQueryData(in)
, mQueryDataType(EQueryDataUsage(in.ReadInt32()))
, mVisibleQueryType(EVisibilityQueryType(in.ReadInt32()))
, mMaxAreaQueryDataCount(in.ReadInt32()) {} // what PutTo writes for the debug data isn't read

void COcclusionData::PutTo(COutputStream& out) const {
  mAreas.PutTo(out);
  mQueryData.PutTo(out);
  out.WriteInt32(mQueryDataType);
  out.WriteInt32(mVisibleQueryType);
  out.WriteInt32(mMaxAreaQueryDataCount);
  mDebugData.PutTo(out);
}

bool COcclusionData::IsValid(ESceneQueryUsage usage) const {
  return GetAreaCount() != 0 && mQueryDataType != kQDU_Invalid && HasSceneData(usage);
}

uchar COcclusionData::GetAreaCount() const { return uchar(mAreas.size()); }

int COcclusionData::GetQueryDataCount(ESceneQueryUsage usage) const { return mQueryData[usage].size(); }

uchar COcclusionData::GetOcclusionAreaId(const CObjectId& id) const {
  const CRoomData* const data = FindAreaData(id);
  return data != nullptr ? data->GetAreaId() : uchar(0xff);
}

const CRoomData* COcclusionData::FindAreaData(const CObjectId& id) const { return mAreas.find_unsorted(id); }

void COcclusionData::AcquireAreaData(CObjectId&& id, CRoomData&& data) {
  mAreas.insert_unsorted(rstl::move(id), rstl::move(data));
  mMaxAreaQueryDataCount = rstl::max_val(mMaxAreaQueryDataCount, data.GetTomeIdCount());
}

const CRoomData& COcclusionData::GetAreaData(uchar area) const { return mAreas.values()[area]; }

ushort COcclusionData::GetAreaGateCount(uchar area) const { return GetAreaData(area).GetGateCount(); }

int COcclusionData::GetMaxGateCount() const {
  int count = 0;
  for (ulong i = 0; i < ulong(long(mAreas.size())); ++i) {
    count += mAreas.values()[i].GetGateCount();
  }
  return count;
}

void COcclusionData::AcquireQueryData(ESceneQueryUsage usage, uint&& id, TDataStream&& stream) {
  TQueryData& data = mQueryData[usage];
  data.insert_unsorted(rstl::move(id), CQueryData(data.size(), rstl::move(stream)));
}

EQueryDataUsage COcclusionData::GetQueryDataType() const { return mQueryDataType; }

EVisibilityQueryType COcclusionData::GetVisibleQueryType() const { return mVisibleQueryType; }

int COcclusionData::GetMaxAreaQueryDataCount() const { return mMaxAreaQueryDataCount; }

int COcclusionData::GetQueryDataSize(ESceneQueryUsage usage) const {
  int size = 0;
  for (int i = 0; i < GetQueryDataCount(usage); ++i) {
    size += GetQueryData(usage, i).GetSize();
  }
  return size;
}

const CQueryData& COcclusionData::GetQueryData(ESceneQueryUsage usage, int index) const {
  return HasSceneData(usage) ? mQueryData[usage].values()[index] : skInvalidQueryData;
}

const CQueryData* COcclusionData::FindQueryData(ESceneQueryUsage usage, uint id) const {
  return mQueryData[usage].find_unsorted(id);
}

uint COcclusionData::GetOcclusionId(uchar area, const CGuid& guid, ENodeType type) const {
  return GetAreaData(area).GetOcclusionId(guid, type);
}

const CNodeResultData& COcclusionData::GetNodeResultsData(ESceneQueryUsage usage, uchar area) const {
  return GetAreaData(area).GetNodeResultsData(usage);
}

bool COcclusionData::HasSceneData(ESceneQueryUsage usage) const { return mQueryData[usage].size() > 0; }

const COcclusionData& COcclusionData::InvalidData() { return skInvalidOcclusionData; }

} // namespace NOcclusion
