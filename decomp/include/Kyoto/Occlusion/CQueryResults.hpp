#pragma once

#include "Kyoto/Occlusion/CMetaData.hpp"

namespace NOcclusion {

typedef rstl::reserved_vector< TIdVector, 2 > TVisibleIds; // the name is a guess

// What can be seen, by its id: all of them in order, and where those of each room and node are.
class CItemResults {
public:
  CItemResults();
  CItemResults(const CMetaData& meta, ESceneQueryUsage usage);
  ~CItemResults();

  void Initialize(const CMetaData& meta, uint usage);
  void Destroy();
  // From the objects that can be seen, each of which stands for several ids.
  bool RecordResults(const CMetaData& meta, const TIndexVector& objects, bool success);
  // From ids in order.
  bool RecordResults(const CMetaData& meta, const TVisibleIds& ids, bool success);
  bool AreResultsValid() const;
  bool HasVisible(uchar area, uchar node) const;
  bool HasVisible(uint id) const;
  bool HasVisible(uchar area) const;
  bool SetVisibleItems(uchar area, uchar node, const CNodeResultData::TRange& range, TBits& bits) const;
  const uint* GetVisibleResults(const SOcclusionIds& ids) const;
  const uint* GetVisibleResults(const SOcclusionIds& ids, uint which) const;

private:
  bool UpdateRanges(const TBits& areas);
  void ResetRanges(const TBits& areas);

  TIdVector mVisibleIds;
  rstl::vector< CNodeResultData::TRanges, TAllocator > mRanges; // for each room: from and to
  TBits mVisibleAreas;
  uint mUsage; // always reset at once
  bool mValid;
};
CHECK_SIZEOF(CItemResults, 0x40);

class CQueryResults {
public:
  CQueryResults();
  ~CQueryResults();

  void Initialize(const rstl::rc_ptr< CMetaData >& meta, uint usage);
  bool RecordResults(const TIndexVector& objects, bool success);
  bool RecordResults(const TVisibleIds& ids, bool success);
  bool AreaResults(uchar area) const;
  bool NodeResults(uchar area, uchar node) const;
  bool IsVisible(const SOcclusionIds& ids) const;
  bool IsVisible(const SOcclusionIds& ids, uint which) const;
  bool IsVisible(uint id) const;
  bool IsVisible(uint id, uint which) const;
  bool HasVisibleResults(const SOcclusionIds& ids) const;
  bool IsValid() const;
  const uchar* GetBitResults(uchar area, uchar node) const;
  const uchar* GetBitResults(uchar area, uchar node, uint which) const;
  const uint* GetVisibleResults(uint id) const;
  const uint* GetVisibleResults(uint id, uint which) const;

private:
  void ProcessItemResults(const CMetaData& meta);

  rstl::rc_ptr< CMetaData > mMetaData;
  CItemResults mItems;
  TBits mBits;
  TBits mAreaMask;
  uint mBitCount;
  bool mValid;
};
CHECK_SIZEOF(CQueryResults, 0x88);

} // namespace NOcclusion
