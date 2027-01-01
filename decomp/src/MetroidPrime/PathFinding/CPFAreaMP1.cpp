#include "MetroidPrime/PathFinding/CPFAreaMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "rstl/algorithm.hpp"

#include <float.h>

uint CPFAreaOctreeMP1::GetChildIndex(const CVector3f& point) const {
  uint index = 0;
  if (point.GetX() < mCenter.GetX()) {
    index = 1;
  }
  if (point.GetZ() > mCenter.GetZ()) {
    index |= 2;
  }
  if (point.GetY() > mCenter.GetY()) {
    index |= 4;
  }
  return index;
}

CPFAreaOctreeMP1::TRegionList* CPFAreaOctreeMP1::GetRegionList(const CVector3f& point) {
  if (mIsLeaf) {
    return &mRegions;
  }
  return mChildren[GetChildIndex(point)]->GetRegionList(point);
}

void CPFAreaOctreeMP1::GetRegionListList(rstl::reserved_vector< TRegionList*, 32 >& lists,
                                         const CVector3f& point, float padding) {
  if (lists.size() >= lists.capacity()) {
    return;
  }
  if (mIsLeaf) {
    lists.push_back(&mRegions);
  } else {
    for (int i = 0; i < 8; ++i) {
      if (mChildren[i]->IsPointInsidePaddedAABox(point, padding)) {
        mChildren[i]->GetRegionListList(lists, point, padding);
      }
    }
  }
}

CPFAreaOctreeMP1::CPFAreaOctreeMP1(CPFAreaMP1& area, CInputStream& in)
: mIsLeaf(in.ReadInt32() != 0), mBounds(in), mCenter(in) {
  mBounds = ConvertFromMP1(mBounds);
  mCenter = ConvertFromMP1(mCenter);
  for (int i = 0; i < 8; ++i) {
    const int child = in.ReadInt32();
    mChildren[i] = mIsLeaf ? nullptr : area.LoadedOctree(child);
  }
  const int count = in.ReadInt32();
  const int first = in.ReadInt32();
  mRegions.set(count, mIsLeaf && area.GetNumRegions() != 0 ? area.LoadedOctreeRegions(first) : nullptr);
}

CPFAreaVersionMP1::CPFAreaVersionMP1(CInputStream& in) { in.ReadInt32(); }

CPFAreaMP1::CPFAreaMP1(CInputStream& in)
: mBestPointDistSq(FLT_MAX)
, mClosestPoint(CVector3f::skZeroVector)
, mCachedRegionList(nullptr)
, mCachedRegionListPoint(CVector3f::skZeroVector)
, mHasCachedRegionList(false)
, mRegionFindCookie(0)
, mVersion(in)
, mNodeItems(in)
, mLinkItems(in)
, mTransform(CTransform4f::skIdentity) {
  const int numRegions = in.ReadInt32();
  mRegionItems.reserve(numRegions);
  mRegionData.reserve(numRegions);
  mRegionData.resize(numRegions, CPFRegionDataMP1());
  int maxRegionNodes = 0;
  for (int i = 0; i < numRegions; ++i) {
    mRegionItems.push_back(CPFRegionMP1(*this, in));
    maxRegionNodes = rstl::max_val(maxRegionNodes, mRegionItems.back().GetNumNodes());
  }
  mPolyPoints.reserve(rstl::max_val(maxRegionNodes, 4));

  const int numWords = (numRegions * (numRegions - 1) / 2 + 31) / 32;
  mConnectionsGroundItems.reserve(numWords);
  for (int i = 0; i < numWords; ++i) {
    mConnectionsGroundItems.push_back(in.ReadUint32());
  }
  mConnectionsFlyersItems.reserve(numWords);
  for (int i = 0; i < numWords; ++i) {
    mConnectionsFlyersItems.push_back(in.ReadUint32());
  }
  const int numUnused = ((numRegions * numRegions + 31) / 32 - numWords) * 2;
  for (int i = 0; i < numUnused; ++i) {
    in.ReadInt32();
  }

  const int numOctreeRegions = in.ReadInt32();
  mOctreeRegionItems.reserve(numOctreeRegions);
  for (int i = 0; i < numOctreeRegions; ++i) {
    mOctreeRegionItems.push_back(&mRegionItems[in.ReadInt32()]);
  }
  mNodes.set(mNodeItems);
  mLinks.set(mLinkItems);
  mRegions.set(mRegionItems);

  const int numOctreeNodes = in.ReadInt32();
  mOctreeItems.reserve(numOctreeNodes);
  for (int i = 0; i < numOctreeNodes; ++i) {
    mOctreeItems.push_back(CPFAreaOctreeMP1(*this, in));
  }
  mOctreeRegions.set(mOctreeRegionItems);
  mOctree.set(mOctreeItems);
  mConnectionsGround.set(mConnectionsGroundItems);
  mConnectionsFlyers.set(mConnectionsFlyersItems);
}

CPFAreaMP1::~CPFAreaMP1() {}

CPFAreaOctreeMP1::TRegionList* CPFAreaMP1::GetOctreeRegionList(const CVector3f& point) {
  if (mHasCachedRegionList && close_enough(point, mCachedRegionListPoint, 0.0001f)) {
    return mCachedRegionList;
  }
  return mOctree.back().GetRegionList(point);
}

int CPFAreaMP1::FindRegions(rstl::reserved_vector< CPFRegionMP1*, 4 >& regions, const CVector3f& point,
                            uint flags, uint indexMask) {
  CPFAreaOctreeMP1::TRegionList* list = GetOctreeRegionList(point);
  for (int i = 0; i < list->size(); ++i) {
    CPFRegionMP1* region = (*list)[i];
    if ((region->GetFlags() & 0xff & flags) && ((region->GetFlags() >> 16) & 0xff & indexMask) &&
        region->IsPointInside(point) &&
        ((flags & 2) || (flags & 4) || region->PointHeight(point) < 3.f)) {
      regions.push_back(region);
      if (regions.size() == regions.capacity()) {
        break;
      }
    }
  }
  return regions.size();
}

CPFRegionMP1* CPFAreaMP1::FindClosestRegion(const CVector3f& point, uint flags, uint indexMask, float padding) {
  rstl::reserved_vector< CPFAreaOctreeMP1::TRegionList*, 32 > lists;
  CPFRegionMP1* result = nullptr;
  mOctree.back().GetRegionListList(lists, point, padding);
  for (int i = 0; i < lists.size(); ++i) {
    CPFAreaOctreeMP1::TRegionList* list = lists[i];
    for (int j = 0; j < list->size(); ++j) {
      CPFRegionMP1* region = (*list)[j];
      if (region->Data()->GetCookie() != mRegionFindCookie) {
        if ((region->GetFlags() & 0xff & flags) && ((region->GetFlags() >> 16) & 0xff & indexMask) &&
            region->IsPointInsidePaddedAABox(point, padding)) {
          if ((flags & 2) || region->PointHeight(point) < 3.f) {
            if (region->FindBestPoint(mPolyPoints, point, flags, padding * padding)) {
              padding = FastSqrtF(region->Data()->GetBestDistanceSquared());
              result = region;
              mClosestPoint = region->Data()->GetBestPoint();
            }
          }
        }
        region->Data()->SetCookie(mRegionFindCookie);
      }
    }
  }
  ++mRegionFindCookie;
  return result;
}

CVector3f CPFAreaMP1::FindClosestReachablePoint(rstl::reserved_vector< CPFRegionMP1*, 4 >& regions,
                                                const CVector3f& point, uint flags, uint indexMask) {
  CVector3f result = CVector3f::skZeroVector;
  float closestDistanceSq = FLT_MAX;
  for (int i = 0; i < GetNumRegions(); ++i) {
    CPFRegionMP1& region = GetRegion(i);
    if ((region.GetFlags() & 0xff & flags) && ((region.GetFlags() >> 16) & 0xff & indexMask)) {
      for (int j = 0; j < regions.size(); ++j) {
        if (PathExists(regions[j], &region, flags)) {
          const float distanceSq = (region.GetCentroid() - point).MagSquared();
          if (distanceSq < closestDistanceSq) {
            closestDistanceSq = distanceSq;
            result = region.GetCentroid();
            break;
          }
        }
      }
    }
  }
  return result;
}

bool CPFAreaMP1::PathExists(const CPFRegionMP1* source, const CPFRegionMP1* destination, uint flags) const {
  if (source == destination || (flags & 4)) {
    return true;
  }
  const int numRegions = GetNumRegions();
  const int sourceIndex = rstl::min_val(source->GetIndex(), destination->GetIndex());
  const int destinationIndex = rstl::max_val(source->GetIndex(), destination->GetIndex());
  const int totalConnections = numRegions * (numRegions - 1) / 2;
  const int remainingConnections = (numRegions - sourceIndex - 1) * (numRegions - sourceIndex) / 2;
  const uint bit = totalConnections - remainingConnections + destinationIndex - (sourceIndex + 1);
  if (flags & 2) {
    return (mConnectionsFlyers[bit / 32] >> (bit % 32)) & 1;
  }
  return (mConnectionsGround[bit / 32] & (1 << (bit % 32))) != 0;
}

const CFactoryFnReturn FPathFindAreaFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                               IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  in.SetEndian(CInputStream::kFEM_Big);
  CPFAreaMP1* const area = NEW CPFAreaMP1(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CPFAreaMP1 >(area));
}

extern const SFactoryDefinition FPathFindAreaFactoryMP1Def;
const SFactoryDefinition FPathFindAreaFactoryMP1Def = {&FPathFindAreaFactoryMP1, 0, 'LPTH'};
