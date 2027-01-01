#pragma once

#include "Kyoto/Occlusion/COcclusionData.hpp"
#include "Kyoto/Occlusion/COcclusionQueryData.hpp"

namespace NOcclusion {

// Where the answers for each room's things are found.
class CMetaData {
public:
  typedef rstl::vector< TIdVector, TAllocator > TQueryDataIds; // the name is a guess

  CMetaData(ESceneQueryUsage usage, const rstl::rc_ptr< COcclusionQueryData >& queryData, const COcclusionData& data,
            const TBits& areas);

  void UpdateAreaMask(const TBits& areas);
  bool HasActiveAreas(const TBits& areas) const;
  void Clear();
  bool IsValid() const;
  bool HasGameThreadData() const;
  ESceneQueryUsage GetQueryScene() const;
  EVisibilityQueryType GetVisibleQueryType() const;
  const TDataVersion& GetVersion() const;
  bool VersionChanged(const TDataVersion& version) const;
  uchar GetAreaCount() const;
  int GetTomeIdCount() const;
  const TBits& GetAreaMask() const;
  bool AreaLoaded(uchar area) const;
  const TQueryDataIds& GetQueryDataIdCache() const;
  const uchar* GetBitResultsAlias(uchar area, uchar node, const rstl::vector< uchar, TAllocator >& bits) const;
  const uchar* GetBitResultsAlias(uchar area, uchar node, const rstl::vector< uchar, TAllocator >& bits,
                                  uint which) const;
  const CNodeResultData::TRanges& GetItemResultRanges(uchar area) const;
  uint GetResultsItemCount() const;
  uint GetResultsByteCount() const;
  uint GetResultsBitCount() const;
  uchar GetNodeCount(const uchar& area) const;
  CNodeResultData::TRange GetNodeBitRange(uchar area, uchar node) const;
  uint GetNodeBitIndex(const SOcclusionIds& ids) const;
  uint GetNodeBitIndex(const SOcclusionIds& ids, uint which) const;

private:
  bool UpdateOcclusionIdMeta(const COcclusionData& data);
  bool UpdateQueryDataIdMeta(const rstl::rc_ptr< COcclusionQueryData >& queryData);

  ESceneQueryUsage mQueryScene;
  EVisibilityQueryType mVisibleQueryType;
  TBits mAreaMask;
  uchar mAreaCount;
  rstl::vector< CNodeResultData, TAllocator > mNodeResults; // for each room
  CNodeResultData::TRange mResultCounts;                    // of all of them: things and bytes
  int mQueryDataIdCount;
  int mTomeIdCount;
  TQueryDataIds mQueryDataIds; // in order
  TDataVersion mVersion;
  bool mValid : 1;
  bool mSharedIds : 1; // the name is a guess
  bool mGameThreadData : 1;
};
CHECK_SIZEOF(CMetaData, 0x68);

} // namespace NOcclusion
