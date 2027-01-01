#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Occlusion/CDebugOcclusionData.hpp"
#include "Kyoto/Occlusion/NOcclusion.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/pair.hpp"

namespace NOcclusion {

// The ids of what a room has, by the kind of thing. The first ones have a node for all of a kind, of those from 7 on
// each has its own.
class CNodeData {
public:
  typedef rstl::vector< rstl::pair< CGuid, uint >, TAllocator > TNodes; // the names are guesses
  typedef rstl::reserved_vector< TNodes, kNT_Count > TNodesByType;

  CNodeData();
  explicit CNodeData(CInputStream& in);

  void AddNode(const CGuid& guid, uchar node, ushort item);
  void Update(uchar area);
  void PutTo(COutputStream& out) const;
  bool HasData() const;
  uchar GetNodeCount() const;
  uint GetItemCount() const;
  ushort GetNodeItemCount(uchar node) const;
  uint GetOcclusionId(const CGuid& guid, ENodeType type) const;
  const TNodesByType& GetKeyNodeTypeIds() const;
  bool operator!=(const CNodeData& other) const;
  bool operator==(const CNodeData& other) const;

private:
  TNodesByType mNodes;
};
CHECK_SIZEOF(CNodeData, 0x88);

// Where the answers for a room's nodes are, in items and in bytes: a start and a count for each.
class CNodeResultData {
public:
  typedef rstl::pair< uint, uint > TRange; // the names are guesses
  typedef rstl::vector< TRange, TAllocator > TRanges;

  CNodeResultData();
  explicit CNodeResultData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  void InitRanges(const CNodeData& nodes, ESceneQueryUsage usage, EQueryDataUsage data);
  void ApplyAreaOffsets(const TRange& offsets);
  uint GetNodeCount() const;
  const TRange& GetResultCounts() const;
  const TRange& GetItemRange(const uchar& node) const;
  const TRange& GetByteRange(const uchar& node) const;
  const TRanges& GetItemRanges() const;
  const TRanges& GetByteRanges() const;

private:
  TRanges mItemRanges;
  TRanges mByteRanges;
  TRange mCounts;
};
CHECK_SIZEOF(CNodeResultData, 0x28);

// What the questions are answered from: made by another company's library, which the game doesn't have.
class CQueryData {
public:
  CQueryData();
  CQueryData(int index, TDataStream&& stream);
  explicit CQueryData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  int GetResourceIndex() const;
  int GetSize() const;
  const uchar* GetData() const;
  const TDataStream& GetStream() const;

private:
  int mResourceIndex;
  TDataStream mStream;
};
CHECK_SIZEOF(CQueryData, 0x18);

class CRoomData {
public:
  CRoomData();
  CRoomData(const CRoomData& other);
  explicit CRoomData(CInputStream& in);

  void PutTo(COutputStream& out) const;
  uint GetOcclusionId(CGuid guid, ENodeType type) const;
  void SetAreaId(uchar area);
  uchar GetAreaId() const;
  void SetGateCount(ushort count);
  ushort GetGateCount() const;
  void SetTomeIds(const TIdVector& ids);
  const TIdVector& GetTomeIds() const;
  int GetTomeIdCount() const;
  const CNodeResultData& GetNodeResultsData(ESceneQueryUsage usage) const;
  void SetNodeData(const CNodeData& nodes, uchar area, ESceneQueryUsage usage, EQueryDataUsage data);
  const CNodeData& GetNodeData() const;

private:
  uchar mAreaId;
  ushort mGateCount;
  TIdVector mTomeIds;
  CNodeData mNodeData;
  rstl::reserved_vector< CNodeResultData, kSQU_Count > mNodeResults;
};
CHECK_SIZEOF(CRoomData, 0xf8);

class COcclusionData {
public:
  typedef rstl::key_value_vector< uint, CQueryData, rstl::less< uint >, TAllocator > TQueryData; // a guess

  COcclusionData();
  COcclusionData(int areaCount, int queryDataCount, EQueryDataUsage usage, EVisibilityQueryType type);
  explicit COcclusionData(CInputStream& in);
  ~COcclusionData();

  void PutTo(COutputStream& out) const;
  bool IsValid(ESceneQueryUsage usage) const;
  uchar GetAreaCount() const;
  int GetQueryDataCount(ESceneQueryUsage usage) const;
  uchar GetOcclusionAreaId(const CObjectId& id) const;
  const CRoomData* FindAreaData(const CObjectId& id) const;
  void AcquireAreaData(CObjectId&& id, CRoomData&& data);
  const CRoomData& GetAreaData(uchar area) const;
  ushort GetAreaGateCount(uchar area) const;
  int GetMaxGateCount() const;
  void AcquireQueryData(ESceneQueryUsage usage, uint&& id, TDataStream&& stream);
  EQueryDataUsage GetQueryDataType() const;
  EVisibilityQueryType GetVisibleQueryType() const;
  int GetMaxAreaQueryDataCount() const;
  int GetQueryDataSize(ESceneQueryUsage usage) const;
  const CQueryData& GetQueryData(ESceneQueryUsage usage, int index) const;
  const CQueryData* FindQueryData(ESceneQueryUsage usage, uint id) const;
  uint GetOcclusionId(uchar area, const CGuid& guid, ENodeType type) const;
  const CNodeResultData& GetNodeResultsData(ESceneQueryUsage usage, uchar area) const;
  bool HasSceneData(ESceneQueryUsage usage) const;
  static const COcclusionData& InvalidData();

private:
  static const COcclusionData skInvalidOcclusionData;
  static const CQueryData skInvalidQueryData;

  rstl::key_value_vector< CObjectId, CRoomData, rstl::less< CObjectId >, TAllocator > mAreas;
  rstl::reserved_vector< TQueryData, kSQU_Count > mQueryData;
  EQueryDataUsage mQueryDataType;
  EVisibilityQueryType mVisibleQueryType;
  int mMaxAreaQueryDataCount;
  CDebugOcclusionData mDebugData;
};
CHECK_SIZEOF(COcclusionData, 0xb8);

} // namespace NOcclusion
