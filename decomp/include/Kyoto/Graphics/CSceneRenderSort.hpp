#pragma once

#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CRenderSceneNode;
class CTransform4f;

namespace NSceneRenderSort {
// Entries are first sorted by this, then by their distance. The names are guesses.
enum ESortType : char {
  kST_Unsorted = 0, // becomes one of the next two when there is a plane
  kST_BelowPlane = 1,
  kST_FromCamera = 2,
  kST_AbovePlane = 5
};
} // namespace NSceneRenderSort

// One thing a node wants to have drawn. The names of the fields are guesses.
struct SSceneRenderSortEntry {
  SSceneRenderSortEntry(const CRenderSceneNode* node, uint data, float distance, const CAABox& bounds);
  SSceneRenderSortEntry(const CRenderSceneNode* node, const CAABox& bounds);

  const CRenderSceneNode* mNode;
  CAABox mBounds;
  NSceneRenderSort::ESortType mType;
  float mDistance;
  uint mData; // the node's own
};
CHECK_SIZEOF(SSceneRenderSortEntry, 0x30);
CHECK_OFFSETOF(SSceneRenderSortEntry, mDistance, 0x24);

// What is drawn in one pass, in order of the distance from the camera. A plane, such as the surface of water, keeps what
// is on one side of it before what is on the other.
class CSceneRenderSort {
public:
  typedef rstl::vector< SSceneRenderSortEntry, NRenderMemory::TReferenceAllocator > TEntries; // the name is a guess

  CSceneRenderSort(NRenderMemory::TAllocator& alloc, const CTransform4f& camera, uint reserve);
  ~CSceneRenderSort();

  bool IsSorted() const;
  void AddSortEntry(const SSceneRenderSortEntry& entry);
  void AddSortEntries(const SSceneRenderSortEntry* entries, uint count);
  void SetSortPlane(const CPlane& plane);
  bool IsSortPlaneValid() const;
  void SortFarToNear();
  void SortNearToFar();
  void ReserveEntries(ulong count);
  void MergeEntries(const CSceneRenderSort& other);

  // The names are guesses.
  inline const TEntries& GetEntries() const { return mEntries; }
  inline bool IsCameraAbovePlane() const { return mCameraAbovePlane; }
  inline NSceneRenderSort::ESortType GetSortType() const { return mSortType; }
  inline void SetSortType(NSceneRenderSort::ESortType type) { mSortType = type; }

private:
  void BinEntriesWithSortPlane();

  TEntries mEntries;
  rstl::optional_object< CPlane > mSortPlane;
  NSceneRenderSort::ESortType mSortType; // what every entry gets
  const CTransform4f* mCamera;
  bool mCameraAbovePlane;
  bool mSorted;
  uint mReserve;
};
CHECK_SIZEOF(CSceneRenderSort, 0x40);
