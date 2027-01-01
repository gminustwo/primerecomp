#include "MetroidPrime/PathFinding/CPFArea.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "Kyoto/NAssetTypesList.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

#include <float.h>

namespace {
const float kMaxHeightNearGround = 30.f;
const float kMaxNodeInfluenceRadius = 10.f;
const float kCachedPointEpsilon = 0.0001f;

typedef rstl::reserved_circular_buffer< CPFNodeData*, 128 > TDirtyNodes;

// Null when it isn't there.
inline CPFNodeData** FindDirtyNode(TDirtyNodes& nodes, const CPFNodeData* data) {
  const TDirtyNodes& all = nodes;
  for (TDirtyNodes::const_iterator it = all.begin(); it != all.end(); ++it) {
    if (*it == data) {
      return const_cast< CPFNodeData** >(&*it);
    }
  }
  return nullptr;
}

// Nodes that may be farther from the open now, or nearer to it. The names are guesses.
class CNodeNearAddedConstraint : public CDirtyInteriorNodePredicate {
public:
  inline explicit CNodeNearAddedConstraint(const CAABox& bounds) : mBounds(bounds) {}
  bool operator()(const CPFNode& node) const override {
    return node.Data() != nullptr && node.Data()->GetDynamicRadius() > FLT_EPSILON && mBounds.PointInside(node.GetPos());
  }

private:
  CAABox mBounds;
};
class CNodeNearRemovedConstraint : public CDirtyInteriorNodePredicate {
public:
  inline explicit CNodeNearRemovedConstraint(const CAABox& bounds) : mBounds(bounds) {}
  bool operator()(const CPFNode& node) const override {
    return node.Data() != nullptr && node.Data()->GetDynamicRadius() < node.Data()->GetStaticRadius() &&
           mBounds.PointInside(node.GetPos());
  }

private:
  CAABox mBounds;
};

// The names are guesses. A node's way to the exterior: what a creature itself or its target is in the way of doesn't count.
const TPathFindObstructions skExteriorIgnore(1 << 5);
// All but the first; the game's compiler made it a bool that is set when the program starts.
inline bool Set() { return true; }
const bool skNearestRegionIgnore = Set();
const SPathFindObstructionEntityIdSet skNoEntities;

inline bool IsInTheOpen(const CPFNode& node) {
  return node.Data() != nullptr &&
         !(CMath::FastMin(node.Data()->GetDynamicRadius(), node.Data()->GetStaticRadius()) <= FLT_EPSILON);
}

// Squared and flat, from the node to the nearest edge of the region with the exterior or an obstructed region behind it.
[[gnu::noinline]] float DistanceSqToExterior(const CPFNode& node, const CPFRegion& region, const CPFArea& area) {
  const CVector3f pos = node.GetPos();
  float best = FLT_MAX;
  for (int i = 0; i < region.GetNumNodes(); ++i) {
    const CPFNode& start = region.GetNode(i);
    const CPFNode& end = region.GetNode((i + 1) % region.GetNumNodes());
    if (IsInTheOpen(start) || IsInTheOpen(end)) {
      continue;
    }
    int link = 0;
    while (link < region.GetNumLinks() && region.GetLink(link).GetNode() != i) {
      ++link;
    }
    if (link < region.GetNumLinks()) {
      const CPFRegion* next = area.GetRegion(region.GetLink(link).GetRegion());
      if (next == nullptr || !next->HasAnyObstruction(skExteriorIgnore, skNoEntities)) {
        continue;
      }
    }
    const CVector3f closest = CLineSeg(start.GetPos(), end.GetPos()).GetClosestPoint(pos);
    const float x = pos.GetX() - closest.GetX();
    const float z = pos.GetZ() - closest.GetZ();
    best = CMath::FastMin(best, x * x + z * z);
  }
  return best;
}

class CLowerAtPoint { // the name is a guess
public:
  inline explicit CLowerAtPoint(const CVector3f& point) : mPoint(point) {}
  inline bool operator()(const CPFRegion* a, const CPFRegion* b) const {
    return a->PointHeight(mPoint) < b->PointHeight(mPoint);
  }

private:
  CVector3f mPoint;
};

// The game's erase gives the item behind it.
template < typename Tree, typename Iterator >
inline Iterator EraseFrom(Tree& tree, const Iterator& at) {
  Iterator next = at;
  ++next;
  tree.erase(at);
  return next;
}

inline bool MatchesFlags(const CPFRegion& region, uint flags, uint creatureMask) {
  return (flags & 0xffff & region.GetFlags()) != 0 && (creatureMask & (region.GetFlags() >> 16)) != 0;
}
} // namespace

CDirtyInteriorNodePredicate::~CDirtyInteriorNodePredicate() {}

CPFArea::CPFArea()
: mBestPointDistSq(FLT_MAX)
, mClosestPoint(CVector3f::skZeroVector)
, mCachedRegionList(nullptr)
, mCachedPoint(CVector3f::skZeroVector)
, mHasCachedRegionList(false)
, mRegionFindCookie(0)
, mNodeInfluenceRadius(0.f)
, x14a7c_(0.f)
, mReservations(TReservationsAllocator(mReservationsMemory))
, mDynamicRegions(TDynamicRegionsAllocator(mDynamicRegionsMemory))
, mTransform(CTransform4f::skIdentity)
, mTick(0)
, mIndex(-1)
, x239f0_(-1)
, mNextDynamicRegionId(-10000) {}

CPFArea::CPFArea(CInputStream& in)
: mBestPointDistSq(FLT_MAX)
, mClosestPoint(CVector3f::skZeroVector)
, mCachedRegionList(nullptr)
, mCachedPoint(CVector3f::skZeroVector)
, mHasCachedRegionList(false)
, mRegionFindCookie(0)
, mNodeInfluenceRadius(0.f)
, x14a7c_(0.f)
, mReservations(TReservationsAllocator(mReservationsMemory))
, mDynamicRegions(TDynamicRegionsAllocator(mDynamicRegionsMemory))
, mTransform(CTransform4f::skIdentity)
, mTick(0)
, mIndex(-1)
, x239f0_(-1)
, mNextDynamicRegionId(-10000) {
  mNodeItems.push_back(in, std::integral_constant< bool, false >());
  mNodeDataItems.push_back(in, std::integral_constant< bool, false >());
  mLinkItems.push_back(in, std::integral_constant< bool, false >());
  const int numRegions = in.ReadInt32();
  mRegionItems.reserve(numRegions);
  mRegionData.reserve(numRegions);
  mRegionData.resize(numRegions, CPFRegionData());
  for (int i = 0; i < numRegions; ++i) {
    mRegionItems.push_back(CPFRegion(*this, in));
  }
  mPolyPoints.reserve(12);
  mConnectivity.reset(NEW CPathConnectivityData(in));
  mVisibility.reset(NEW CVisibilityConnectivityData(in));
  mJumpLinkHeights.reset(NEW CAreaJumpLinkHeightData(in));

  const int numTreeRegions = in.ReadInt32();
  mTreeRegionItems.reserve(numTreeRegions);
  for (int i = 0; i < numTreeRegions; ++i) {
    mTreeRegionItems.push_back(&mRegionItems[in.ReadInt32()]);
  }
  mNodes.set(mNodeItems);
  mNodeData.set(mNodeDataItems);
  mLinks.set(mLinkItems);
  mRegions.set(mRegionItems);

  const int numTreeNodes = in.ReadInt32();
  mTreeItems.reserve(numTreeNodes);
  for (int i = 0; i < numTreeNodes; ++i) {
    mTreeItems.push_back(CPFAreaTree(*this, in));
  }
  x14a7c_ = in.ReadReal32();
  mTreeRegions.set(mTreeRegionItems);
  mTree.set(mTreeItems);

  int numInteriorNodes = 0;
  for (int i = 0; i < mNodes.size(); ++i) {
    CPFNode& node = mNodes[i];
    if (node.mDataIndex >= 0) {
      node.mData = &mNodeData[node.mDataIndex];
      mNodeInfluenceRadius = CMath::FastMax(node.mData->mStaticRadius, mNodeInfluenceRadius);
      if (node.mData->mNode == nullptr) {
        node.mData->mNode = &node;
        if (node.mData != nullptr && node.mData->mStaticRadius > FLT_EPSILON) {
          ++numInteriorNodes;
        }
      }
    }
  }
  mNodeInfluenceRadius = CMath::FastMin(kMaxNodeInfluenceRadius, mNodeInfluenceRadius);
  mInteriorNodeData.reserve(numInteriorNodes);
  for (int i = 0; i < mNodeData.size(); ++i) {
    if (mNodeData[i].mNode != nullptr && mNodeData[i].mStaticRadius > FLT_EPSILON) {
      mInteriorNodeData.push_back(i);
    }
  }

  const int numPoints = in.ReadInt32();
  if (numPoints > 0) {
    mPointItems.reserve(numPoints);
    for (int i = 0; i < numPoints; ++i) {
      mPointItems.push_back(NPathFindPoint::CPFPoint(in));
    }
    const int numLinks = in.ReadInt32();
    mPointLinkItems.reserve(numLinks);
    for (int i = 0; i < numLinks; ++i) {
      mPointLinkItems.push_back(in.ReadInt32());
    }
    const int numLinkCosts = in.ReadInt32();
    mPointLinkCostItems.reserve(numLinkCosts);
    for (int i = 0; i < numLinkCosts; ++i) {
      mPointLinkCostItems.push_back(in.ReadReal32());
    }
    const int numConnectionWords = (numPoints * (numPoints - 1) / 2 + 31) / 32;
    mPointConnectionItems.reserve(numConnectionWords);
    for (int i = 0; i < numConnectionWords; ++i) {
      mPointConnectionItems.push_back(in.ReadUint32());
    }
    mPoints.set(mPointItems);
    mPointLinks.set(mPointLinkItems);
    mPointLinkCosts.set(mPointLinkCostItems);
    mPointConnections.set(mPointConnectionItems);
    for (int i = 0; i < numPoints; ++i) {
      mPoints[i].Fixup(*this);
    }
    mPointSearchList.reset(NEW NPathFindPoint::CPFPointSearchList(numPoints));
  }
}

CPFArea::CPFArea(const CPFArea& other)
: mBestPointDistSq(FLT_MAX)
, mClosestPoint(CVector3f::skZeroVector)
, mCachedRegionList(nullptr)
, mCachedPoint(CVector3f::skZeroVector)
, mHasCachedRegionList(false)
, mRegionFindCookie(0)
, mNodeItems(other.mNodeItems)
, mNodeDataItems(other.mNodeDataItems)
, mLinkItems(other.mLinkItems)
, mNodeInfluenceRadius(other.mNodeInfluenceRadius)
, x14a7c_(other.x14a7c_)
, mReservations(TReservationsAllocator(mReservationsMemory))
, mDynamicRegions(TDynamicRegionsAllocator(mDynamicRegionsMemory))
, mTransform(CTransform4f::skIdentity)
, mTick(0)
, mIndex(-1)
, x239f0_(-1)
, mNextDynamicRegionId(-10000) {
  const int numRegions = other.mRegionItems.size();
  mRegionItems.reserve(numRegions);
  mRegionData.reserve(numRegions);
  mRegionData.resize(numRegions, CPFRegionData());
  for (int i = 0; i < numRegions; ++i) {
    mRegionItems.push_back(CPFRegion(*this, other.mRegionItems[i], other));
  }
  mPolyPoints.reserve(12);
  mConnectivity.reset(NEW CPathConnectivityData(*other.mConnectivity));
  mVisibility.reset(NEW CVisibilityConnectivityData(*other.mVisibility));
  mJumpLinkHeights.reset(NEW CAreaJumpLinkHeightData(*other.mJumpLinkHeights));

  const int numTreeRegions = other.mTreeRegionItems.size();
  mTreeRegionItems.reserve(numTreeRegions);
  for (int i = 0; i < numTreeRegions; ++i) {
    mTreeRegionItems.push_back(&mRegionItems[other.mTreeRegionItems[i]->GetIndex()]);
  }
  mNodes.set(mNodeItems);
  mNodeData.set(mNodeDataItems);
  mLinks.set(mLinkItems);
  mRegions.set(mRegionItems);

  const int numTreeNodes = other.mTreeItems.size();
  mTreeItems.reserve(numTreeNodes);
  for (int i = 0; i < numTreeNodes; ++i) {
    mTreeItems.push_back(CPFAreaTree(*this, other.mTreeItems[i], other));
  }
  mTreeRegions.set(mTreeRegionItems);
  mTree.set(mTreeItems);

  int numInteriorNodes = 0;
  for (int i = 0; i < mNodes.size(); ++i) {
    CPFNode& node = mNodes[i];
    if (node.mDataIndex >= 0) {
      node.mData = &mNodeData[node.mDataIndex];
      if (node.mData->mNode == nullptr) {
        node.mData->mNode = &node;
        if (node.mData != nullptr && node.mData->mStaticRadius > FLT_EPSILON) {
          ++numInteriorNodes;
        }
      }
    }
  }
  mInteriorNodeData.reserve(numInteriorNodes);
  for (int i = 0; i < mNodeData.size(); ++i) {
    if (mNodeData[i].mNode != nullptr && mNodeData[i].mStaticRadius > FLT_EPSILON) {
      mInteriorNodeData.push_back(i);
    }
  }

  const int numPoints = other.mPointItems.size();
  if (numPoints > 0) {
    mPointItems.reserve(numPoints);
    for (int i = 0; i < numPoints; ++i) {
      mPointItems.push_back(other.mPoints[i]);
    }
    mPointLinkItems.reserve(other.mPointLinkItems.size());
    for (int link : other.mPointLinkItems) {
      mPointLinkItems.push_back(link);
    }
    mPointLinkCostItems.reserve(other.mPointLinkCostItems.size());
    for (float cost : other.mPointLinkCostItems) {
      mPointLinkCostItems.push_back(cost);
    }
    mPointConnectionItems.reserve((numPoints * (numPoints - 1) / 2 + 31) / 32);
    for (uint word : other.mPointConnectionItems) {
      mPointConnectionItems.push_back(word);
    }
    mPoints.set(mPointItems);
    mPointConnections.set(mPointConnectionItems);
    mPointLinks.set(mPointLinkItems);
    mPointLinkCosts.set(mPointLinkCostItems);
    mPointSearchList.reset(NEW NPathFindPoint::CPFPointSearchList(numPoints));
  }
}

CPFArea::~CPFArea() {}

void CPFArea::Update(uint tick) {
  mTick = tick;
  if (mConstraintsAdded.valid()) {
    DirtyInteriorNodeDynamicRadius_if(CNodeNearAddedConstraint(*mConstraintsAdded));
    mConstraintsAdded.clear();
  }
  if (mConstraintsRemoved.valid()) {
    DirtyInteriorNodeDynamicRadius_if(CNodeNearRemovedConstraint(*mConstraintsRemoved));
    mConstraintsRemoved.clear();
  }
  // One a frame.
  if (!mDirtyInteriorNodes.empty()) {
    CPFNode* const node = (*mDirtyInteriorNodes.first())->mNode;
    if (node != nullptr) {
      UpdateInteriorNodeDynamicRadius(*node);
    }
    mDirtyInteriorNodes.pop_front();
  }
}

void CPFArea::SetTransform(const CTransform4f& xf) { mTransform = xf; }

CVector3f CPFArea::TransformToAR(const CVector3f& point) const {
  return mTransform.TransposeRotate(point - mTransform.GetTranslation());
}

CVector3f CPFArea::TransformToWR(const CVector3f& point) const { return mTransform * point; }

CPFAreaTree::TRegionList* CPFArea::AreaTreeRegionList(const CVector3f& point) {
  if (mHasCachedRegionList && close_enough(point, mCachedPoint, kCachedPointEpsilon)) {
    return mCachedRegionList;
  }
  return mTree.back().RegionList(point);
}

bool CPFArea::CheckCreatureFlagsAndNearGround(const CPFRegion* region, const CVector3f& point, uint flags, bool a,
                                              ENearGroundCheckFilter filter) const {
  if (((flags & 6) != 0 && a) || filter == kNG_Any) {
    return true;
  }
  return filter == kNG_Unknown0 && region->PointHeight(point) < kMaxHeightNearGround;
}

// A region, or what it was split into.
inline void CPFArea::GatherRegions(TRegions& out, CPFRegion* region, bool splitUp) const {
  if (splitUp && region->HasChildren()) {
    rstl::vector< rstl::ncrc_ptr< CPFRegion > > leafs;
    leafs.reserve(mDynamicRegions.size());
    region->GetLeafRegions(leafs);
    for (int i = 0; i < leafs.size(); ++i) {
      if (out.size() < out.capacity()) {
        out.push_back(leafs[i].get());
      }
    }
  } else if (out.size() < out.capacity()) {
    out.push_back(region);
  }
}

// False when it was looked at before in this search.
inline bool CPFArea::VisitRegion(CPFRegion* region) const {
  if (region->Data()->GetCookie() == mRegionFindCookie) {
    return false;
  }
  region->Data()->SetCookie(mRegionFindCookie);
  return true;
}

CPFRegion* CPFArea::FindClosestRegionAR(const CVector3f& point, uint flags, uint creatureMask, bool a,
                                        float maxDistance, TObstructions obstructions,
                                        const SPathFindObstructionEntityIdSet& entities, ENearGroundCheckFilter filter,
                                        EDynamicRegionBehavior dynamicRegions) {
  CPFRegion* closest = nullptr;
  CPFAreaTree::TRegionLists lists;
  mTree.back().RegionListList(lists, point, maxDistance);
  for (int i = 0; i < lists.size(); ++i) {
    for (int j = 0; j < lists[i]->size(); ++j) {
      CPFRegion* const found = (*lists[i])[j];
      if (!VisitRegion(found)) {
        continue;
      }
      TRegions regions;
      GatherRegions(regions, found, dynamicRegions == kDR_Unknown1);
      for (CPFRegion* region : regions) {
        if (!MatchesFlags(*region, flags, creatureMask) || region->HasAnyObstruction(obstructions, entities)) {
          continue;
        }
        const CVector3f& min = region->GetBounds().GetMinPoint();
        const CVector3f& max = region->GetBounds().GetMaxPoint();
        if (point.GetX() >= min.GetX() - maxDistance && point.GetX() <= max.GetX() + maxDistance &&
            point.GetY() >= min.GetY() - maxDistance && point.GetY() <= max.GetY() + maxDistance &&
            point.GetZ() >= min.GetZ() - maxDistance && point.GetZ() <= max.GetZ() + maxDistance &&
            CheckCreatureFlagsAndNearGround(region, point, flags, a, filter) &&
            region->FindBestPoint(mPolyPoints, point, flags, a, maxDistance * maxDistance)) {
          maxDistance = FastSqrtF(region->Data()->GetBestDistanceSquared());
          mClosestPoint = region->Data()->GetBestPoint();
          closest = region;
        }
      }
    }
  }
  ++mRegionFindCookie;
  return closest;
}

CPFRegion* CPFArea::FindClosestRegionWR(const CVector3f& point, uint flags, uint creatureMask, bool a,
                                        float maxDistance, TObstructions obstructions,
                                        const SPathFindObstructionEntityIdSet& entities, ENearGroundCheckFilter filter,
                                        EDynamicRegionBehavior dynamicRegions) {
  return FindClosestRegionAR(TransformToAR(point), flags, creatureMask, a, maxDistance, obstructions, entities, filter,
                             dynamicRegions);
}

bool CPFArea::IsPointInRegionsAR(const CVector3f& point, uint flags, uint creatureMask, bool a,
                                 TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                 ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  const CPFAreaTree::TRegionList& list = *AreaTreeRegionList(point);
  for (int i = 0; i < list.size(); ++i) {
    CPFRegion* region = list[i];
    if (dynamicRegions == kDR_Unknown1 && region->HasChildren()) {
      region = region->GetLeafRegionAtPoint(point).get();
    }
    if (region != nullptr && MatchesFlags(*region, flags, creatureMask) && region->IsPointInside(point) &&
        !region->HasAnyObstruction(obstructions, entities) &&
        CheckCreatureFlagsAndNearGround(region, point, flags, a, filter)) {
      return true;
    }
  }
  return false;
}

bool CPFArea::IsPointInRegionsWR(const CVector3f& point, uint flags, uint creatureMask, bool a,
                                 TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                 ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  return IsPointInRegionsAR(TransformToAR(point), flags, creatureMask, a, obstructions, entities, filter,
                            dynamicRegions);
}

int CPFArea::FindRegionsAR(TRegions& regions, const CVector3f& point, uint flags, uint creatureMask, bool a,
                           TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                           ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  const CPFAreaTree::TRegionList& list = *AreaTreeRegionList(point);
  for (int i = 0; i < list.size(); ++i) {
    CPFRegion* region = list[i];
    if (dynamicRegions == kDR_Unknown1 && region->HasChildren()) {
      region = region->GetLeafRegionAtPoint(point).get();
    }
    if (region != nullptr && MatchesFlags(*region, flags, creatureMask) && region->IsPointInside(point) &&
        !region->HasAnyObstruction(obstructions, entities) &&
        CheckCreatureFlagsAndNearGround(region, point, flags, a, filter)) {
      regions.reserve_by_double_for_push_back_if_overflowed();
      regions.push_back(region);
    }
  }
  if (regions.size() > 1) {
    rstl::sort(regions.data(), regions.data() + regions.size(), CLowerAtPoint(point));
  }
  return regions.size();
}

int CPFArea::FindRegionsWR(TRegions& regions, const CVector3f& point, uint flags, uint creatureMask, bool a,
                           TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                           ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  return FindRegionsAR(regions, TransformToAR(point), flags, creatureMask, a, obstructions, entities, filter,
                       dynamicRegions);
}

int CPFArea::FindRegionsAR(TRegions& regions, const CAABox& box, uint flags, uint creatureMask, bool a,
                           TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                           ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  CPFAreaTree::TRegionLists lists;
  mTree.back().RegionListList(lists, box);
  for (int i = 0; i < lists.size(); ++i) {
    for (int j = 0; j < lists[i]->size(); ++j) {
      CPFRegion* const found = (*lists[i])[j];
      if (!VisitRegion(found)) {
        continue;
      }
      TRegions parts;
      GatherRegions(parts, found, dynamicRegions == kDR_Unknown1);
      for (CPFRegion* region : parts) {
        if (MatchesFlags(*region, flags, creatureMask) && region->GetBounds().DoBoundsOverlap(box) &&
            !region->HasAnyObstruction(obstructions, entities) &&
            CheckCreatureFlagsAndNearGround(region, box.ClosestPointAlongVector(region->GetNormal()), flags, a,
                                            filter)) {
          regions.reserve_by_double_for_push_back_if_overflowed();
          regions.push_back(region);
        }
      }
    }
  }
  ++mRegionFindCookie;
  return regions.size();
}

int CPFArea::FindRegionsWR(TRegions& regions, const CAABox& box, uint flags, uint creatureMask, bool a,
                           TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                           ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions) {
  return FindRegionsAR(regions, box.GetTransformedAABox(mTransform.GetQuickInverse()), flags, creatureMask, a,
                       obstructions, entities, filter, dynamicRegions);
}

rstl::optional_object< CVector3f >
CPFArea::FindClosestReachableRegionCentroidAR(const TRegions& from, const CVector3f& point, float maxDistance,
                                              uint flags, uint creatureMask, TObstructions obstructions,
                                              const SPathFindObstructionEntityIdSet& entities,
                                              const SJumpHeightInfo& jump) {
  rstl::optional_object< CVector3f > closest;
  float closestDistSq = FLT_MAX;
  CPFAreaTree::TRegionLists lists;
  mTree.back().RegionListList(lists, point, maxDistance);
  for (int i = 0; i < lists.size(); ++i) {
    for (int j = 0; j < lists[i]->size(); ++j) {
      CPFRegion* const found = (*lists[i])[j];
      if (!VisitRegion(found)) {
        continue;
      }
      TRegions regions;
      GatherRegions(regions, found, true);
      for (CPFRegion* region : regions) {
        if (!MatchesFlags(*region, flags, creatureMask) || region->HasAnyObstruction(obstructions, entities)) {
          continue;
        }
        for (int k = 0; k < from.size(); ++k) {
          if (PathExists(from[k], region, flags, jump)) {
            const float distSq = (region->GetCentroid() - point).MagSquared();
            if (distSq < closestDistSq) {
              closest = region->GetCentroid();
              closestDistSq = distSq;
              break;
            }
          }
        }
      }
    }
  }
  ++mRegionFindCookie;
  return closest;
}

rstl::optional_object< CVector3f >
CPFArea::FindClosestReachableRegionCentroidWR(const TRegions& from, const CVector3f& point, float maxDistance,
                                              uint flags, uint creatureMask, TObstructions obstructions,
                                              const SPathFindObstructionEntityIdSet& entities,
                                              const SJumpHeightInfo& jump) {
  return FindClosestReachableRegionCentroidAR(from, TransformToAR(point), maxDistance, flags, creatureMask,
                                              obstructions, entities, jump);
}

rstl::optional_object< CVector3f >
CPFArea::FindClosestReachablePointAR(const TRegions& from, const TRegions& to, EPointInRegions inRegions,
                                     const CVector3f& point, uint flags, uint creatureMask, bool a,
                                     TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                     const SJumpHeightInfo& jump) {
  rstl::optional_object< CVector3f > closest;
  TRegions fromParts;
  TRegions toParts;
  for (CPFRegion* region : from) {
    GatherRegions(fromParts, region, true);
  }
  for (CPFRegion* region : to) {
    GatherRegions(toParts, region, true);
  }

  const bool onGround = (flags & 6) == 0 || !a;
  float closestDistSq = FLT_MAX;
  for (CPFRegion* start : fromParts) {
    if (!MatchesFlags(*start, flags, creatureMask) || start->HasAnyObstruction(obstructions, entities)) {
      continue;
    }
    for (CPFRegion* region : toParts) {
      if (!MatchesFlags(*region, flags, creatureMask) || region->HasAnyObstruction(obstructions, entities) ||
          !PathExists(start, region, flags, jump)) {
        continue;
      }
      if (inRegions == kPI_InRegions) {
        CVector3f reached = point;
        if (onGround) {
          region->DropToGround(reached);
        }
        return reached;
      }
      if (region->FindBestPoint(mPolyPoints, point, flags, a, closestDistSq)) {
        closest = region->Data()->GetBestPoint();
        closestDistSq = region->Data()->GetBestDistanceSquared();
        if (onGround) {
          region->DropToGround(*closest);
        }
      }
    }
  }
  return closest;
}

rstl::optional_object< CVector3f >
CPFArea::FindClosestReachablePointWR(const TRegions& from, const TRegions& to, EPointInRegions inRegions,
                                     const CVector3f& point, uint flags, uint creatureMask, bool a,
                                     TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                     const SJumpHeightInfo& jump) {
  return FindClosestReachablePointAR(from, to, inRegions, TransformToAR(point), flags, creatureMask, a, obstructions,
                                     entities, jump);
}

bool CPFArea::PathExists(const CPFRegion* from, const CPFRegion* to, uint flags, const SJumpHeightInfo& jump) const {
  if (from == to || (flags & 4) != 0) {
    return true;
  }
  const uint fromIndex = from->GetStaticIndex();
  const uint toIndex = to->GetStaticIndex();
  if ((flags & 2) != 0) {
    return mConnectivity->PathExists(CPathConnectivityData::kPCG_Unknown3, fromIndex, toIndex);
  }
  if ((flags & 0x108) == 0) {
    return mConnectivity->PathExists((flags & 0x10) != 0 ? CPathConnectivityData::kPCG_Unknown4
                                                        : CPathConnectivityData::kPCG_Ground,
                                     fromIndex, toIndex);
  }
  if (!mConnectivity->PathExists((flags & 0x100) != 0 ? CPathConnectivityData::kPCG_Unknown2
                                                     : CPathConnectivityData::kPCG_Unknown1,
                                 fromIndex, toIndex)) {
    return false;
  }
  if (from->GetX5c() == -1 || to->GetX5c() == -1) {
    return false;
  }
  if (from->GetX5c() == to->GetX5c()) {
    return true;
  }
  const SJumpHeightInfo& needed = mJumpLinkHeights->GetHeightForPath(from->GetX5c(), to->GetX5c());
  return jump.mUp >= needed.mUp && jump.mDown >= needed.mDown;
}

SNavMeshRayCastResult CPFArea::NavMeshRayCast(const CPFRegion& start, const CVector3f& from,
                                              const CVector2f& direction, float length, float radius, float height,
                                              uint flags, TObstructions obstructions,
                                              const SPathFindObstructionEntityIdSet& entities) const {
  const CPFRegion* region = &start;
  CVector3f point = from;
  int previous = -1;
  for (;;) {
    if (region->HasChildren()) {
      rstl::vector< rstl::ncrc_ptr< CPFRegion > > leaves;
      leaves.reserve(mDynamicRegions.size());
      region->GetLeafRegions(leaves);
      rstl::ncrc_ptr< CPFRegion > nearest;
      float nearestDistSq = __FLT_MAX__;
      for (int i = 0; i < leaves.size(); ++i) {
        CVector3f hit = point;
        int edge;
        if (leaves[i]->GetFirstRegionIntersectionPoint(point, direction, CPFRegion::kEI_Unknown0, hit, edge)) {
          const float distSq = (hit - point).MagSquared();
          if (distSq < nearestDistSq) {
            nearest = leaves[i];
            nearestDistSq = distSq;
          }
        }
      }
      if (!nearest) {
        return NPathFindUtils::BuildNavMeshRayCastResult(from, point, *region, *this, length);
      }
      region = nearest.get();
    }

    // Through the first link it meets.
    uint tried = 0;
    const CPFRegion* next = nullptr;
    for (int i = 0; i < region->GetNumLinks(); ++i) {
      const CPFLink& link = region->GetLink(i);
      if (link.IsOffMesh()) {
        continue;
      }
      CVector3f hit = point;
      if (link.GetRegion() == previous || !region->GetIntersectionWithLink(point, direction, link, hit)) {
        tried |= 1u << link.GetNode();
        continue;
      }
      point = hit;
      const CPFRegion* other = GetRegion(link.GetRegion());
      if (!(other->GetHeight() < height) && region->CanFitThroughLink(*this, link, radius, obstructions, entities) &&
          !other->HasAnyObstruction(obstructions, entities) && (flags & 0xffff & other->GetFlags())) {
        CVector3f left = CVector3f::skZeroVector;
        CVector3f right = CVector3f::skZeroVector;
        region->GetAdjustedLinkPoints(link, left, right, radius, obstructions, entities);
        const float x = point.GetX() - from.GetX();
        const float z = point.GetZ() - from.GetZ();
        if (NPathFindUtils::IsPointInsideLineSegment(CVector2f(hit.GetX(), hit.GetZ()),
                                                     CVector2f(left.GetX(), left.GetZ()),
                                                     CVector2f(right.GetX(), right.GetZ())) &&
            !(x * x + z * z > length * length)) {
          next = other;
        }
      }
      if (next == nullptr) {
        return NPathFindUtils::BuildNavMeshRayCastResult(from, point, *region, *this, length);
      }
      break;
    }
    if (next != nullptr) {
      previous = region->GetIndex();
      region = next;
      continue;
    }

    // Or up to the edge.
    for (int i = 0; i < region->GetNumNodes(); ++i) {
      if ((tried >> i) & 1) {
        continue;
      }
      CVector3f hit = point;
      if (region->GetIntersectionWithLineSegment(point, direction, region->GetNode(i),
                                                 region->GetNode((i + 1) % region->GetNumNodes()), hit)) {
        point = hit;
        break;
      }
    }
    return NPathFindUtils::BuildNavMeshRayCastResult(from, point, *region, *this, length);
  }
}

bool CPFArea::LineOfSightExists(const CPFRegion* from, const CPFRegion* to) const {
  return from == to || mVisibility->LineOfSightExists(from->GetStaticIndex(), to->GetStaticIndex());
}

CPFRegion* CPFArea::GetRegion(int index) const {
  if (index >= 0) {
    return &mRegions[index];
  }
  if (index <= -10000) {
    const TDynamicRegions::const_iterator it = mDynamicRegions.find(index);
    if (it != mDynamicRegions.end()) {
      return it->second;
    }
  }
  return nullptr;
}

int CPFArea::AllocateDynamicRegionId() { return mNextDynamicRegionId--; }

void CPFArea::AddDynamicRegion(CPFRegion* region) {
  if (uint(mDynamicRegions.size()) < 1024) {
    mDynamicRegions.insert(rstl::pair< int, CPFRegion* >(region->GetIndex(), region));
    mDynamicRegionAdded.Send(*this, *region);
  }
}

void CPFArea::RemoveDynamicRegion(CPFRegion* region) {
  mDynamicRegionRemoved.Send(*this, *region);
  mDynamicRegions.erase(region->GetIndex());
  if (region->IsLeaf()) {
    region->ClearAllObstructions(*this);
  }
  region->ForEachDynamicNodeData([this](CPFNodeData* data) {
    if (CPFNodeData** at = FindDirtyNode(mDirtyInteriorNodes, data)) {
      mDirtyInteriorNodes.erase(TDirtyNodes::iterator(&mDirtyInteriorNodes, at));
    }
  });
}

void CPFArea::NotifyRevertedToStatic(const CPFRegion& region) {
  mRegionRevertedToStatic.Send(*this, region.GetIndex());
}

rstl::single_ptr< ISlot >
CPFArea::ConnectRegionRevertedToStatic(const TFunctorR< void, const CPFArea&, const int >& callback) {
  return mRegionRevertedToStatic.Connect(callback);
}

rstl::single_ptr< ISlot >
CPFArea::ConnectDynamicRegionAdded(const TFunctorR< void, const CPFArea&, const CPFRegion& >& callback) {
  return mDynamicRegionAdded.Connect(callback);
}

rstl::single_ptr< ISlot >
CPFArea::ConnectDynamicRegionRemoved(const TFunctorR< void, const CPFArea&, const CPFRegion& >& callback) {
  return mDynamicRegionRemoved.Connect(callback);
}

int CPFArea::GetReservationCountForRegion(int region) const {
  const TReservations::const_iterator it = mReservations.find(region);
  return it != mReservations.end() ? it->second.size() : 0;
}

void CPFArea::RequestRegionReservation(int region, uint id, float priority) {
  if (mReservations.find(region) == mReservations.end() && uint(mReservations.size()) >= 32) {
    return;
  }
  mReservations[region].insert(SRegionReservationsSetKey(id, priority));
}

void CPFArea::ReleaseRegionReservation(int region, uint id) {
  const TReservations::iterator it = mReservations.find(region);
  if (it == mReservations.end()) {
    return;
  }
  TReservationSet& set = it->second;
  for (TReservationSet::iterator at = set.begin(); at != set.end();) {
    const TReservationSet::iterator current = at;
    ++at;
    if (current->mId == id) {
      EraseFrom(set, current);
      break;
    }
  }
  if (set.size() == 0) {
    EraseFrom(mReservations, it);
  }
}

bool CPFArea::CanUseReservedRegion(int region, uint id) const {
  const TReservations::const_iterator it = mReservations.find(region);
  return it == mReservations.end() || it->second.size() < 1 || it->second.begin()->mId == id;
}

void CPFArea::DirtyInteriorNodeDynamicRadius_if(const CDirtyInteriorNodePredicate& predicate) {
  for (int i = 0; i < mInteriorNodeData.size(); ++i) {
    CPFNode* const node = mNodeData[mInteriorNodeData[i]].mNode;
    if (node != nullptr && predicate(*node)) {
      SetInteriorNodeDynamicRadiusDirty(*node, true);
    }
  }
  for (TDynamicRegions::iterator it = mDynamicRegions.begin(); it != mDynamicRegions.end(); ++it) {
    it->second->ForEachLeafNode([this, &predicate](CPFNode& node) {
      if (predicate(node)) {
        SetInteriorNodeDynamicRadiusDirty(node, true);
      }
    });
  }
}

// How far it is to the exterior or to something in the way, over all regions nearby that can be reached.
void CPFArea::UpdateInteriorNodeDynamicRadius(CPFNode& node) {
  if (node.HasAnyObstruction(skExteriorIgnore, skNoEntities)) {
    node.SetDynamicRadiusToExterior(0.f);
    return;
  }
  CPFRegion* const start =
      FindClosestRegionAR(node.GetPos() + CVector3f::skUpVector * 1.5f, 1, 1, false, 5.f, TPathFindObstructions(skNearestRegionIgnore ? 0xfe : 0),
                          skNoEntities, kNG_Any, kDR_Unknown1);
  if (start == nullptr) {
    node.SetDynamicRadiusToExterior(0.f);
    return;
  }
  const CVector3f extent =
      CVector3f::skOneVector *
      CMath::FastMin(node.mData != nullptr ? node.mData->mStaticRadius : 0.f, kMaxNodeInfluenceRadius);
  const CAABox bounds(node.GetPos() - extent, node.GetPos() + extent);
  float distSq = DistanceSqToExterior(node, *start, *this);
  const float staticRadius = node.mData != nullptr ? node.mData->mStaticRadius : 0.f;
  distSq = CMath::FastMin(staticRadius * staticRadius, distSq);

  mClosedSet.Clear();
  mOpenList.Clear();
  mOpenList.Push(start);
  while (CPFRegion* region = mOpenList.Pop()) {
    mClosedSet.Add(region->GetIndex());
    for (int i = 0; i < region->GetNumLinks(); ++i) {
      CPFRegion* const next = GetRegion(region->GetLink(i).GetRegion());
      CPFRegion* const parent = region->Data()->GetParent();
      if (region->HasChildren()) {
        rstl::vector< rstl::ncrc_ptr< CPFRegion > > leaves;
        leaves.reserve(mDynamicRegions.size());
        region->GetLeafRegions(leaves);
        const CPFLink& link = parent->GetLink(parent->GetLinkToRegion(region->GetIndex()));
        for (const rstl::ncrc_ptr< CPFRegion >& leaf : leaves) {
          if (leaf->GetOverlappingLink(link, *parent, 0.f) == -1 || mOpenList.Test(leaf.get()) ||
              mClosedSet.Test(leaf->GetIndex()) || leaf->HasAnyObstruction() ||
              !leaf->GetBounds().DoBoundsOverlap(bounds)) {
            continue;
          }
          distSq = CMath::FastMin(distSq, DistanceSqToExterior(node, *leaf, *this));
          leaf->Data()->SetParent(parent);
          mOpenList.Push(leaf.get());
        }
      } else if (next != parent && !mOpenList.Test(next) && !mClosedSet.Test(next->GetIndex()) &&
                 !(next->GetFlags() & 8) && !next->HasAnyObstruction() && next->GetBounds().DoBoundsOverlap(bounds)) {
        distSq = CMath::FastMin(distSq, DistanceSqToExterior(node, *next, *this));
        next->Data()->SetParent(region);
        mOpenList.Push(next);
      }
    }
  }
  node.SetDynamicRadiusToExterior(CMath::SqrtF(distSq));
}

CPFArea::TDirtyInteriorNodes::const_iterator CPFArea::FindDirtyInteriorNode(CPFNode& node) {
  const TDirtyInteriorNodes& all = mDirtyInteriorNodes;
  TDirtyInteriorNodes::const_iterator it = all.begin();
  while (it != all.end() && *it != node.mData) {
    ++it;
  }
  return it;
}

CPFArea::TDirtyInteriorNodes::const_iterator CPFArea::FindDirtyInteriorNode(const CPFNodeData* data) {
  const TDirtyInteriorNodes& all = mDirtyInteriorNodes;
  TDirtyInteriorNodes::const_iterator it = all.begin();
  while (it != all.end() && *it != data) {
    ++it;
  }
  return it;
}

void CPFArea::SetInteriorNodeDynamicRadiusDirty(CPFNode& node, bool dirty) {
  if (node.mData == nullptr) {
    return;
  }
  CPFNodeData** const at = FindDirtyNode(mDirtyInteriorNodes, node.mData);
  if (at != nullptr) {
    if (!dirty) {
      mDirtyInteriorNodes.erase(TDirtyNodes::iterator(&mDirtyInteriorNodes, at));
    }
  } else if (dirty) {
    if (mDirtyInteriorNodes.full()) {
      UpdateInteriorNodeDynamicRadius(node);
    } else {
      mDirtyInteriorNodes.push_back(node.mData);
    }
  }
}

void CPFArea::RequestUpdateInteriorNodeRadiusToExterior(CPFNodeData* data) {
  if (mDirtyInteriorNodes.size() < 128 && FindDirtyNode(mDirtyInteriorNodes, data) == nullptr) {
    mDirtyInteriorNodes.push_back(data);
  }
}

// Where a constraint at the node changes the others.
inline CAABox CPFArea::InteriorNodeBounds(const CPFNode& node) const {
  const CVector3f extent = CVector3f::skOneVector * (2.f * mNodeInfluenceRadius);
  return CAABox(node.GetPos() - extent, node.GetPos() + extent);
}

static inline void Accumulate(rstl::optional_object< CAABox >& all, const CAABox& box) {
  if (all.valid()) {
    all->AccumulateBounds(box.GetMinPoint());
    all->AccumulateBounds(box.GetMaxPoint());
  } else {
    all = box;
  }
}

void CPFArea::NotifyInteriorNodeConstraintAdded(const CPFNode& node) {
  Accumulate(mConstraintsAdded, InteriorNodeBounds(node));
}

void CPFArea::NotifyInteriorNodeConstraintRemoved(const CPFNode& node) {
  Accumulate(mConstraintsRemoved, InteriorNodeBounds(node));
}

const CPFAreaLink& CPFArea::GetAreaLinkByIndex(int index) const { return mAreaLinks[index]; }

CPFAreaLink& CPFArea::AreaLinkByIndex(int index) const { return const_cast< CPFAreaLink& >(mAreaLinks[index]); }

const CPFAreaLink* CPFArea::GetAreaLinkById(int id) const {
  if (id != -1) {
    for (rstl::vector< CPFAreaLink >::const_iterator it = mAreaLinks.begin(); it != mAreaLinks.end(); ++it) {
      if (it->GetId() == id) {
        return &*it;
      }
    }
  }
  return nullptr;
}

bool CPFArea::HasLinkToPathFindArea(int area) const {
  for (rstl::vector< CPFAreaLink >::const_iterator it = mAreaLinks.begin(); it != mAreaLinks.end(); ++it) {
    if (it->GetTargetArea() == area && !it->GetX42()) {
      return true;
    }
  }
  return false;
}

void CPFArea::AddAreaLink(const CPFAreaLink& link) {
  rstl::reserve_more(mAreaLinks, 1);
  mAreaLinks.push_back(link);
}

void CPFArea::RemoveAreaLink(int id) {
  for (rstl::vector< CPFAreaLink >::iterator it = mAreaLinks.begin(); it != mAreaLinks.end(); ++it) {
    if (it->GetId() == id) {
      mAreaLinks.erase(it);
      return;
    }
  }
}

void CPFArea::RemoveAllAreaLinksToAreaById(int area) {
  rstl::vector< CPFAreaLink >::iterator it = mAreaLinks.begin();
  while (it != mAreaLinks.end()) {
    if (it->GetTargetArea() == area) {
      it = mAreaLinks.erase(it);
    } else {
      ++it;
    }
  }
}

int CPFArea::GetPointIndex(const NPathFindPoint::CPFPoint& point) const { return int(&point - mPoints.data()); }

bool CPFArea::PointPathExists(int from, int to) const {
  if (from == to) {
    return true;
  }
  const int count = mPoints.size();
  const int low = from < to ? from : to;
  const int high = from < to ? to : from;
  const uint bit = count * (count - 1) / 2 - (count - low) * (count - low - 1) / 2 + high - low - 1;
  return (mPointConnections[bit / 32] >> (bit & 31)) & 1;
}

bool CPFArea::PointPathExists(const NPathFindPoint::CPFPoint* from, const NPathFindPoint::CPFPoint* to) const {
  if (from == nullptr || to == nullptr) {
    return false;
  }
  return from == to || PointPathExists(GetPointIndex(*from), GetPointIndex(*to));
}

int CPFArea::CurrentVersion() { return int(NAssetTypesList::query_asset_type_info_by_type(ResType())->mVersion); }

uint CPFArea::ResType() { return 'PATH'; }

const CFactoryFnReturn FPathFindAreaFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                            IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  CPFArea* const area = NEW CPFArea(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CPFArea >(area));
}

extern const SFactoryDefinition FPathFindAreaFactoryDef;
const SFactoryDefinition FPathFindAreaFactoryDef = {&FPathFindAreaFactory, 0, 'PATH'};
