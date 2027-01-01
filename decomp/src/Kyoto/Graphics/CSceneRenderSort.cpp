#include "Kyoto/Graphics/CSceneRenderSort.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

using namespace NSceneRenderSort;

SSceneRenderSortEntry::SSceneRenderSortEntry(const CRenderSceneNode* node, uint data, float distance,
                                             const CAABox& bounds)
: mNode(node), mBounds(bounds), mType(kST_Unsorted), mDistance(distance), mData(data) {}

SSceneRenderSortEntry::SSceneRenderSortEntry(const CRenderSceneNode* node, const CAABox& bounds)
: mNode(node), mBounds(bounds), mType(kST_Unsorted), mDistance(0.f), mData(0) {}

CSceneRenderSort::CSceneRenderSort(NRenderMemory::TAllocator& alloc, const CTransform4f& camera, uint reserve)
: mEntries(NRenderMemory::TReferenceAllocator(alloc))
, mSortType(kST_Unsorted)
, mCamera(&camera)
, mCameraAbovePlane(false)
, mSorted(false)
, mReserve(reserve) {}

CSceneRenderSort::~CSceneRenderSort() {}

bool CSceneRenderSort::IsSorted() const { return mSorted || mEntries.empty(); }

void CSceneRenderSort::AddSortEntry(const SSceneRenderSortEntry& entry) {
  if (mEntries.empty()) {
    mEntries.reserve(mReserve);
  }
  rstl::reserve_by_doubling(mEntries, ulong(long(mEntries.size()) + 1), 1);
  mEntries.push_back(entry);
  mEntries.back().mType = mSortType;
  mSorted = false;
}

void CSceneRenderSort::AddSortEntries(const SSceneRenderSortEntry* entries, uint count) {
  if (entries == nullptr || count == 0) {
    return;
  }
  if (mEntries.empty()) {
    mEntries.reserve(mReserve);
  }
  rstl::reserve_by_doubling(mEntries, ulong(long(mEntries.size())) + count, count);
  for (uint i = 0; i < count; ++i) {
    AddSortEntry(entries[i]);
  }
}

void CSceneRenderSort::SetSortPlane(const CPlane& plane) {
  mSortPlane = plane;
  mCameraAbovePlane = mSortPlane->GetHeight(mCamera->GetTranslation()) > 0.f;
}

bool CSceneRenderSort::IsSortPlaneValid() const { return mSortPlane.valid(); }

void CSceneRenderSort::SortFarToNear() {
  BinEntriesWithSortPlane();
  const CVector3f forward = mCamera->GetColumn(2);
  const float camera = CVector3f::Dot(forward, mCamera->GetTranslation());
  for (SSceneRenderSortEntry& entry : mEntries) {
    entry.mDistance += CVector3f::Dot(forward, entry.mBounds.ClosestPointAlongVector(forward)) - camera;
  }

  if (!mSortPlane.valid()) {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mDistance > b.mDistance;
    });
  } else if (mSortPlane->GetConstant() <= CVector3f::Dot(mCamera->GetTranslation(), mSortPlane->GetNormal())) {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mType == b.mType ? a.mDistance > b.mDistance : a.mType < b.mType;
    });
  } else {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mType == b.mType ? a.mDistance > b.mDistance : a.mType > b.mType;
    });
  }
  mSorted = true;
}

void CSceneRenderSort::BinEntriesWithSortPlane() {
  if (!mSortPlane.valid()) {
    return;
  }
  for (SSceneRenderSortEntry& entry : mEntries) {
    if (entry.mType == kST_FromCamera) {
      const CVector3f offset = entry.mBounds.GetCenterPoint() - mCamera->GetTranslation();
      entry.mDistance += offset.MagSquared();
    } else if (entry.mType == kST_Unsorted) {
      const CVector3f& normal = mSortPlane->GetNormal();
      const float furthest = mSortPlane->GetHeight(entry.mBounds.FurthestPointAlongVector(normal));
      const float closest = mSortPlane->GetHeight(entry.mBounds.ClosestPointAlongVector(normal));
      if (furthest * closest < 0.f) { // the plane goes through it: it counts as on the camera's side
        entry.mType = mCameraAbovePlane ? kST_AbovePlane : kST_BelowPlane;
      } else {
        entry.mType = furthest >= 0.f ? kST_AbovePlane : kST_BelowPlane;
      }
    }
  }
}

void CSceneRenderSort::SortNearToFar() {
  BinEntriesWithSortPlane();
  const CVector3f forward = mCamera->GetColumn(2);
  for (SSceneRenderSortEntry& entry : mEntries) {
    entry.mDistance += CVector3f::Dot(forward, entry.mBounds.ClosestPointAlongVector(forward));
  }

  if (!mSortPlane.valid()) {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mDistance < b.mDistance;
    });
  } else if (mSortPlane->GetConstant() <= CVector3f::Dot(mCamera->GetTranslation(), mSortPlane->GetNormal())) {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mType == b.mType ? a.mDistance < b.mDistance : a.mType < b.mType;
    });
  } else {
    rstl::sort(mEntries.begin(), mEntries.end(), [](const SSceneRenderSortEntry& a, const SSceneRenderSortEntry& b) {
      return a.mType == b.mType ? a.mDistance < b.mDistance : a.mType > b.mType;
    });
  }
  mSorted = true;
}

void CSceneRenderSort::ReserveEntries(ulong count) { mEntries.reserve(count); }

void CSceneRenderSort::MergeEntries(const CSceneRenderSort& other) {
  if (other.mSortPlane.valid()) {
    mSortPlane = other.mSortPlane;
    mCameraAbovePlane = other.mCameraAbovePlane;
  }
  mEntries.insert_into(mEntries.end(), ulong(other.mEntries.size()), other.mEntries.begin());
}
