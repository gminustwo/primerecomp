#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CLineSeg.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

static const SPathFindObstructionEntityIdSet kNoEntities;

static inline CVector3f ToArea(const CPFArea& area, const CVector3f& point) {
  return area.GetTransform().TransposeRotate(point - area.GetTransform().GetTranslation());
}
static inline CVector2f Flat(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

bool NPathFindUtils::IsPointInsideLineSegment(const CVector2f& point, const CVector2f& start, const CVector2f& end) {
  const CVector2f line(end.GetX() - start.GetX(), end.GetY() - start.GetY());
  const bool afterStart =
      CVector2f::Dot(CVector2f(point.GetX() - start.GetX(), point.GetY() - start.GetY()), line) >= 0.f;
  const bool beforeEnd = CVector2f::Dot(CVector2f(point.GetX() - end.GetX(), point.GetY() - end.GetY()), line) <= 0.f;
  return afterStart & beforeEnd;
}

SNavMeshRayCastResult NPathFindUtils::BuildNavMeshRayCastResult(const CVector3f& from, const CVector3f& to,
                                                                const CPFRegion& region, const CPFArea& area,
                                                                float length) {
  const CVector3f delta = to - from;
  const float distSq = delta.GetX() * delta.GetX() + delta.GetZ() * delta.GetZ();
  if (!(distSq > length * length)) {
    CVector3f end = to;
    region.DropToGround(end);
    return SNavMeshRayCastResult(area.GetTransform() * end, region.GetIndex(), true);
  }
  CVector3f end = from + delta.AsNormalizedOrZero() * length;
  region.DropToGround(end);
  return SNavMeshRayCastResult(area.GetTransform() * end, region.GetIndex(), false);
}

const CPFRegion* CPathPoint::GetRegion() const {
  if (mRegion == -1) {
    return nullptr;
  }
  const CPFArea* area = mAreas->AreaById(mArea);
  return area != nullptr ? area->GetRegion(mRegion) : nullptr;
}

CPFRegion* CPathPoint::Region() const {
  if (mRegion == -1) {
    return nullptr;
  }
  CPFArea* area = mAreas->AreaById(mArea);
  return area != nullptr ? area->GetRegion(mRegion) : nullptr;
}

CVector3f CPathPoint::GetPointWR() const {
  const CPFArea* area = mAreas->GetAreaById(mArea);
  return area != nullptr ? area->GetTransform() * mPoint : mPoint;
}

void CPathPoint::SetPointWR(const CVector3f& point) {
  if (const CPFArea* area = mAreas->GetAreaById(mArea)) {
    mPoint = ToArea(*area, point);
  }
}

rstl::optional_object< CVector3f > CPathPoint::GetEdgePoint1WR() const {
  if (mEdgePoint1.valid()) {
    if (const CPFArea* area = mAreas->GetAreaById(mArea)) {
      return area->GetTransform() * *mEdgePoint1;
    }
  }
  return rstl::optional_object< CVector3f >();
}

rstl::optional_object< CVector3f > CPathPoint::GetEdgePoint2WR() const {
  if (mEdgePoint2.valid()) {
    if (const CPFArea* area = mAreas->GetAreaById(mArea)) {
      return area->GetTransform() * *mEdgePoint2;
    }
  }
  return rstl::optional_object< CVector3f >();
}

CVector3f CPathEdge::CalculateClosestPoint(const CVector3f& from, const CVector3f& to) const {
  const CVector2f left = Flat(mLeft.GetPointWR());
  const CVector2f right = Flat(mRight.GetPointWR());
  const CVector2f edge(right.GetX() - left.GetX(), right.GetY() - left.GetY());
  if (!edge.IsNormalizable()) {
    return mLeft.GetPointWR();
  }
  const CVector2f start = Flat(from);
  const CVector2f direction(to.GetX() - from.GetX(), to.GetZ() - from.GetZ());
  const float cross = edge.GetY() * direction.GetX() - edge.GetX() * direction.GetY();
  if (__builtin_fabsf(cross) < 0.00001f) {
    return (mLeft.GetPointWR() + mRight.GetPointWR()) * 0.5f;
  }
  const float t = -((edge.GetY() * start.GetX() - edge.GetX() * start.GetY()) -
                    (left.GetX() * edge.GetY() - left.GetY() * edge.GetX())) /
                  cross;
  const CVector2f way = direction * t;
  const CVector2f point(start.GetX() + way.GetX(), start.GetY() + way.GetY());
  const CVector2f along(point.GetX() - left.GetX(), point.GetY() - left.GetY());
  if (CVector2f::Dot(along, edge) <= 0.f) {
    return mLeft.GetPointWR();
  }
  if (CVector2f::Dot(CVector2f(point.GetX() - right.GetX(), point.GetY() - right.GetY()), edge) >= 0.f) {
    return mRight.GetPointWR();
  }
  const float part = CMath::Clamp(0.f, along.Magnitude() / edge.Magnitude(), 1.f);
  const float leftHeight = mLeft.GetPointWR().GetY();
  return CVector3f(point.GetX(), leftHeight + part * (mRight.GetPointWR().GetY() - mLeft.GetPointWR().GetY()),
                   point.GetY());
}

CPathFindSearch::CPathFindSearch(CPFAreaManager& areas, TUniqueId owner, uint flags, TObstructions a, TObstructions b,
                                 float radius, float c, float height, float d, float e, float f, float g, float h,
                                 float i, float j, float k, float l, uint m, EPathFindBuilderType builder, uint n,
                                 CPFRegion::ERootPosition root, float o, CPFArea::ENearGroundCheckFilter filter,
                                 float p)
: mAreas(&areas)
, mArea(-1)
, mCurWayPoint(0)
, mPathCost(0.f)
, mResult(kPSR_None)
, mHeight(height)
, mRadius(radius)
, mRadiusToExterior(c)
, mMaxJumpUp(d)
, mMaxJumpDown(e)
, mMaxStepUp(f)
, mJumpCost(g)
, mLongJumpCost(h)
, mTurnCost(i)
, mObstructionCost(j)
, mAvoidPositionCost(k)
, mReservedCost(l)
, mHeightChangeWeight(0.8f)
, mMaxSearchRadiusOutsideRegion(5.f)
, mFlags(flags)
, mCreatureMask(m)
, mAvoidanceFilter(n)
, mAvoidanceCost(50.f)
, mObstructions(uchar(a.GetBits() | b.GetBits()))
, mIgnorableObstructions(b)
, mRootPosition(root)
, mMinimumJumpDistance2D(o)
, mNearGroundCheckFilter(filter)
, mMaxCeilingMargin(rstl::min_val(0.5f * height, p))
, mBuilder(builder)
, mAdjustPathHeights(this, &CPathFindSearch::DefaultAdjustPathHeights)
, xc7c_(0)
, mHasJumps(false)
, mHasObstructions(false)
, mHasStepsUp(false)
, xc83_(false)
, mHasAirRegions(false)
, mSearchesOtherAreas(false)
, xc86_(false)
, mInAir(false) {
  mObstructionEntities.mIds[0] = owner;
}

CPathFindSearch::CPathFindSearch(const CPathFindSearch& other)
: mAreas(other.mAreas)
, mArea(other.mArea)
, mCurWayPoint(0)
, mPathCost(0.f)
, mResult(kPSR_None)
, mHeight(other.mHeight)
, mRadius(other.mRadius)
, mRadiusToExterior(other.mRadiusToExterior)
, mMaxJumpUp(other.mMaxJumpUp)
, mMaxJumpDown(other.mMaxJumpDown)
, mMaxStepUp(other.mMaxStepUp)
, mJumpCost(other.mJumpCost)
, mLongJumpCost(other.mLongJumpCost)
, mTurnCost(other.mTurnCost)
, mObstructionCost(other.mObstructionCost)
, mAvoidPositionCost(other.mAvoidPositionCost)
, mReservedCost(other.mReservedCost)
, mHeightChangeWeight(other.mHeightChangeWeight)
, mMaxSearchRadiusOutsideRegion(other.mMaxSearchRadiusOutsideRegion)
, mFlags(other.mFlags)
, mCreatureMask(other.mCreatureMask)
, mAvoidanceFilter(other.mAvoidanceFilter)
, mAvoidanceCost(other.mAvoidanceCost)
, mObstructions(other.mObstructions)
, mIgnorableObstructions(other.mIgnorableObstructions)
, mObstructionEntities(other.mObstructionEntities)
, mRootPosition(other.mRootPosition)
, mMinimumJumpDistance2D(other.mMinimumJumpDistance2D)
, mNearGroundCheckFilter(other.mNearGroundCheckFilter)
, mMaxCeilingMargin(other.mMaxCeilingMargin)
, mBuilder(other.mBuilder)
, mAdjustPathHeights(this, &CPathFindSearch::DefaultAdjustPathHeights)
, mPositionToAvoid(other.mPositionToAvoid)
, xc7c_(0)
, mHasJumps(false)
, mHasObstructions(false)
, mHasStepsUp(false)
, xc83_(false)
, mHasAirRegions(false)
, mSearchesOtherAreas(other.mSearchesOtherAreas)
, xc86_(other.xc86_)
, mInAir(other.mInAir) {}

CPathFindSearch::~CPathFindSearch() { ResetPath(); }

CPathFindSearch& CPathFindSearch::operator=(const CPathFindSearch& other) {
  mAreas = other.mAreas;
  mArea = other.mArea;
  mWayPoints.clear();
  mCurWayPoint = 0;
  mPathCost = 0.f;
  mResult = kPSR_None;
  mResultCallbacks.clear();
  mHeight = other.mHeight;
  mRadius = other.mRadius;
  mRadiusToExterior = other.mRadiusToExterior;
  mMaxJumpUp = other.mMaxJumpUp;
  mMaxJumpDown = other.mMaxJumpDown;
  mMaxStepUp = other.mMaxStepUp;
  mJumpCost = other.mJumpCost;
  mLongJumpCost = other.mLongJumpCost;
  mTurnCost = other.mTurnCost;
  mObstructionCost = other.mObstructionCost;
  mAvoidPositionCost = other.mAvoidPositionCost;
  mReservedCost = other.mReservedCost;
  mHeightChangeWeight = other.mHeightChangeWeight;
  mMaxSearchRadiusOutsideRegion = other.mMaxSearchRadiusOutsideRegion;
  mFlags = other.mFlags;
  mCreatureMask = other.mCreatureMask;
  mAvoidanceFilter = other.mAvoidanceFilter;
  mAvoidanceCost = other.mAvoidanceCost;
  mObstructions = other.mObstructions;
  mIgnorableObstructions = other.mIgnorableObstructions;
  mObstructionEntities = other.mObstructionEntities;
  mRootPosition = other.mRootPosition;
  mMinimumJumpDistance2D = other.mMinimumJumpDistance2D;
  mNearGroundCheckFilter = other.mNearGroundCheckFilter;
  mMaxCeilingMargin = other.mMaxCeilingMargin;
  mBuilder = other.mBuilder;
  mFailedSearches.clear();
  mAdjustPathHeights = other.mAdjustPathHeights;
  mPositionToAvoid = other.mPositionToAvoid;
  mHasJumps = false;
  mHasObstructions = false;
  mHasStepsUp = false;
  xc83_ = false;
  mHasAirRegions = false;
  mSearchesOtherAreas = other.mSearchesOtherAreas;
  xc86_ = other.xc86_;
  mInAir = other.mInAir;
  return *this;
}

void CPathFindSearch::DefaultAdjustPathHeights(void*) {
  if (mWayPoints.size() < 3 || !MovesInAir()) {
    return;
  }
  const float halfHeight = mHeight * 0.5f;
  const float lastHeight = mWayPoints.back().GetPoint().GetY();
  for (int i = 1; i < mWayPoints.size() - 1; ++i) {
    CPathPoint& point = mWayPoints[i];
    if (const CPFRegion* region = point.GetRegion()) {
      point.Point().SetY(CMath::Clamp(halfHeight + point.GetPoint().GetY(), lastHeight,
                                      region->GetCentroid().GetY() + region->GetHeight() - halfHeight));
    }
  }
  for (int pass = 0; pass < 3; ++pass) {
    for (int i = 1; i < mWayPoints.size() - 1; ++i) {
      CPathPoint& point = mWayPoints[i];
      if (const CPFRegion* region = point.GetRegion()) {
        region->DropToGround(point.Point());
        const float between = (1.f - mHeightChangeWeight) * mWayPoints[i - 1].GetPoint().GetY() +
                              mHeightChangeWeight * mWayPoints[i + 1].GetPoint().GetY();
        point.Point().SetY(CMath::Clamp(halfHeight + point.GetPoint().GetY(), between,
                                        region->GetCentroid().GetY() + region->GetHeight() - halfHeight));
      }
    }
  }
}

void CPathFindSearch::ResetPath() {
  mCurWayPoint = 0;
  mPathCost = 0.f;
  mPathLength = 0.f;
  mWayPoints.clear();
  mHasJumps = false;
  mHasObstructions = false;
  mHasStepsUp = false;
  xc83_ = false;
  mHasAirRegions = false;
}

void CPathFindSearch::SetArea(int area) { mArea = area; }
CPFArea* CPathFindSearch::Area() const { return mAreas->AreaById(mArea); }
const CPFArea* CPathFindSearch::GetArea() const { return mAreas->AreaById(mArea); }

void CPathFindSearch::OnPathFindAreaUnload(const CPFArea& area) {
  for (int i = 0; i < mWayPoints.size(); ++i) {
    if (mWayPoints[i].GetArea() == area.GetIndex()) {
      ResetPath();
      break;
    }
  }
  if (mArea == area.GetIndex()) {
    mArea = -1;
  }
}

void CPathFindSearch::NotifySearchResult(EPathSearchResult result) const {
  for (const TResultCallback& callback : mResultCallbacks) {
    callback(result);
  }
}

void CPathFindSearch::ConnectPathSearchResult(const TResultCallback& callback) {
  rstl::reserve_more(mResultCallbacks, 1);
  mResultCallbacks.push_back(callback);
}

void CPathFindSearch::NotifyTargetAreaNotValid() const { NotifySearchResult(kPSR_NoDestPoint); }

EPathSearchResult CPathFindSearch::Search(const CVector3f& from, const CVector3f& to,
                                          const rstl::optional_object< CVector3f >& direction, void* data) {
  const EPathSearchResult result =
      mSearchesOtherAreas ? SearchMultiArea(from, to, direction) : SearchSingleArea(from, to, direction);
  if (result == kPSR_Success) {
    mAdjustPathHeights(data);
    CalculatePathLength();
  } else {
    mPathLength = 0.f;
  }
  NotifySearchResult(result);
  return result;
}

inline CVector3f CPathFindSearch::ToAreaAdjusted(const CPFArea& area, const CVector3f& point) const {
  return ToArea(area, CVector3f(point.GetX(), MovesInAir() ? point.GetY() : point.GetY() + 2.f, point.GetZ()));
}

// The more, the closer a step passes the position to keep away from.
inline float CPathFindSearch::AvoidanceCost(const CVector3f& from, const CVector3f& to) const {
  CVector3f closest = from;
  if (!close_enough(from, to, 0.0001f)) {
    closest = CLineSeg(from, to).GetClosestPoint(*mPositionToAvoid.mPosition);
  }
  const float offsetSq = Flat(*mPositionToAvoid.mPosition - closest).MagSquared();
  const float distanceSq = mPositionToAvoid.mDistance * mPositionToAvoid.mDistance;
  const float part = CMath::Clamp(0.f, (offsetSq * offsetSq) / (distanceSq * distanceSq), 1.f);
  return mAvoidPositionCost * (1.f - part);
}

// The way points after those of the areas before. False when there is no room for all.
inline bool CPathFindSearch::AppendPath(TPoints& points, float cost) const {
  const int had = points.size();
  for (int i = 0; i < mWayPoints.size() && points.size() < points.capacity(); ++i) {
    CPathPoint point = mWayPoints[i];
    point.SetCost(cost + point.GetCost());
    points.push_back(point);
  }
  return points.size() == had + mWayPoints.size();
}

EPathSearchResult CPathFindSearch::SearchMultiArea(const CVector3f& from, const CVector3f& to,
                                                   const rstl::optional_object< CVector3f >& direction) {
  ResetPath();
  CPFArea* const area = Area();
  if (area == nullptr || area->AreaLinks().size() == 0) {
    return SearchSingleArea(from, to, direction);
  }

  // The best without leaving the area.
  TPoints bestPoints;
  float bestCost = __FLT_MAX__;
  EPathSearchResult bestResult = kPSR_NoPath;
  bool bestHasJumps = false;
  bool bestHasObstructions = false;
  bool bestHasStepsUp = false;
  bool bestHasAirRegions = false;
  if (area->IsPointInRegionsAR(ToAreaAdjusted(*area, to), mFlags, mCreatureMask, mInAir, mObstructions,
                               mObstructionEntities, mNearGroundCheckFilter, CPFArea::kDR_Unknown1)) {
    bestResult = SearchSingleArea(from, to, direction);
    if (bestResult == kPSR_Success) {
      bestPoints = mWayPoints;
      bestCost = mPathCost;
      bestHasJumps = mHasJumps;
      bestHasObstructions = mHasObstructions;
      bestHasStepsUp = mHasStepsUp;
      bestHasAirRegions = mHasAirRegions;
    }
  }

  typedef rstl::fixed_allocator< 128, 32 > TIdAllocator;
  typedef rstl::red_black_tree< int, int, false, rstl::identity< int, true >, rstl::less< int >, TIdAllocator > TIds;
  TIdAllocator::memory closedMemory;
  TIds closed((TIdAllocator(closedMemory)));
  CPFAreaLinkOpenList open;
  open.Clear();
  closed.clear();
  CPFArea* const goalArea = CPFAreaFromPointWR(GetSearchAdjustedPointWR(to, mFlags, mInAir), kAS_Closest);
  if (goalArea == nullptr) {
    return mResult = kPSR_NoDestPoint;
  }

  // From link to link, first through those of the area.
  CPFAreaLink* last = nullptr;
  TRegions fromRegions;
  TRegions toRegions;
  for (bool isFirst = true;; isFirst = false) {
    CPFAreaLink* const current = open.Pop();
    CPFArea* currentArea = area;
    if (!isFirst) {
      if (current == nullptr) {
        break;
      }
      closed.insert(current->GetId());
      currentArea = mAreas->AreaById(current->GetTargetArea());
      if (currentArea == nullptr) {
        continue;
      }
      if (currentArea == goalArea) {
        last = current;
        break;
      }
    }
    for (int i = 0; i < currentArea->AreaLinks().size(); ++i) {
      CPFAreaLink& link = currentArea->AreaLinkByIndex(i);
      if (current != nullptr) {
        if (link.GetName() == current->GetName() && !(link.GetName() == CStringCRC32::Empty())) {
          continue;
        }
        if (link.GetTargetArea() == current->GetSourceArea() &&
            (to - link.GetTargetPointWR(*mAreas)).MagSquared() > (to - current->Data().GetPoint()).MagSquared()) {
          continue;
        }
      }
      if (link.GetWidth() < mRadius || link.GetHeight() < mHeight || (link.GetX42() && !(link.GetX43() && xc86_)) ||
          (link.IsJump() && !(mFlags & 0xa))) {
        continue;
      }
      float extra = 0.f;
      if ((!(mFlags & 2) || !mInAir) && link.IsJump()) {
        if (!(mFlags & 8)) {
          continue;
        }
        const float targetHeight = link.GetTargetPointWR(*mAreas).GetY();
        const float delta = targetHeight - link.GetSourcePointWR(*mAreas).GetY();
        if (!(delta >= -0.5f - mMaxJumpDown) || !(delta <= mMaxJumpUp + 0.5f)) {
          continue;
        }
        extra = mJumpCost + 0.f;
      }
      if (link.GetX42() && link.GetX43()) {
        extra += link.GetCost();
      }
      if (mPositionToAvoid.mPosition.valid()) {
        const CVector3f source = link.GetSourcePointWR(*mAreas);
        extra += AvoidanceCost(source, link.GetTargetPointWR(*mAreas));
      }

      const CVector3f& start = current != nullptr ? current->Data().GetPoint() : from;
      const CVector3f source = ToAreaAdjusted(*currentArea, start);
      const CVector3f dest = ToAreaAdjusted(*currentArea, link.GetSourcePointWR(*mAreas));
      fromRegions.clear();
      toRegions.clear();
      FindRegions(*currentArea, fromRegions, source, mFlags);
      if (current == nullptr && fromRegions.size() == 0) {
        if (CPFRegion* region = FindClosestRegion(*currentArea, source, mFlags, mMaxSearchRadiusOutsideRegion)) {
          fromRegions.push_back(region);
        }
      }
      FindRegions(*currentArea, toRegions, dest, mFlags);
      if (PathExists(*currentArea, fromRegions, toRegions, mFlags) != kPSR_Success) {
        continue;
      }

      const CVector3f target = link.GetTargetPointWR(*mAreas);
      float g;
      if (current != nullptr) {
        g = current->Data().GetG() + FastSqrtF((target - start).MagSquared());
      } else {
        g = FastSqrtF((link.GetSourcePointWR(*mAreas) - from).MagSquared());
      }
      g = extra + g;
      const float h = FastSqrtF((to - target).MagSquared());
      if (bestCost < g + h) {
        continue;
      }
      if ((closed.find(link.GetId()) != closed.end() || open.Test(&link)) && link.Data().GetCost() <= g + h) {
        continue;
      }
      if (open.Test(&link)) {
        open.Pop(&link);
      } else {
        closed.erase(link.GetId());
      }
      link.Data().Setup(current, target, g, h);
      open.Push(&link);
    }
  }

  EPathSearchResult result = bestResult;
  if (last != nullptr) {
    TPoints points;
    CPFAreaLink* first = last;
    while (CPFAreaLink* parent = first->Data().GetParent()) {
      parent->Data().SetNext(first);
      first = parent;
    }
    const int ownArea = mArea;

    // Already on the way over the first link?
    bool isOnLink = false;
    if (!first->IsJump()) {
      const CVector3f source = first->GetSourcePointWR(*mAreas);
      const CVector3f target = first->GetTargetPointWR(*mAreas);
      const CVector3f way(target.GetX() - source.GetX(), 0.f, target.GetZ() - source.GetZ());
      const CVector3f side = CVector3f::Cross(way, CVector3f::skUpVector).AsNormalizedOrZero();
      const CVector3f toSource(source.GetX() - from.GetX(), 0.f, source.GetZ() - from.GetZ());
      const CVector3f toTarget(target.GetX() - from.GetX(), 0.f, target.GetZ() - from.GetZ());
      isOnLink = CVector3f::Dot(way, toSource) * CVector3f::Dot(way, toTarget) <= 0.f &&
                 __builtin_fabsf(CVector3f::Dot(side, toSource)) < first->GetWidth();
    }
    float cost = 0.f;
    if (isOnLink) {
      ResetPath();
      const CPFArea* sourceArea = mAreas->AreaById(first->GetSourceArea());
      mWayPoints.push_back(MakePoint(ToArea(*sourceArea, from), -1, -1, CPathPoint::kPT_Walk, 0.f));
      cost = (first->GetTargetPointWR(*mAreas) - from).Magnitude() + 0.f;
    } else {
      mArea = first->GetSourceArea();
      result = SearchSingleArea(from, first->GetSourcePointWR(*mAreas), direction);
      if (result != kPSR_Success) {
        mArea = ownArea;
      }
    }
    if (isOnLink || result == kPSR_Success) {
      bool hasJumps = mHasJumps || first->IsJump();
      bool hasObstructions = mHasObstructions;
      bool hasStepsUp = mHasStepsUp;
      bool hasAirRegions = mHasAirRegions;
      bool isWhole = AppendPath(points, cost);
      cost += mPathCost;
      const CPFAreaLink* next = first;
      if (isWhole) {
        points.back().SetLink(next->GetTargetArea(), next->GetId());
        if (!(mFlags & 2) || !mInAir) {
          if ((mFlags & 0x100) && first->IsLongJump()) {
            points.back().SetType(CPathPoint::kPT_LongJump);
            cost += mLongJumpCost;
          } else if (next->IsJump()) {
            points.back().SetType(CPathPoint::kPT_Jump);
            cost += mJumpCost;
          }
        }
      }
      result = kPSR_Success;
      for (CPFAreaLink* link = first; link != nullptr && points.size() < points.capacity();) {
        mArea = link->GetTargetArea();
        rstl::optional_object< CVector3f > heading;
        if (points.size() >= 2) {
          const CVector3f end = points[points.size() - 1].GetPointWR();
          const CVector3f start = points[points.size() - 2].GetPointWR();
          const CVector3f delta(end.GetX() - start.GetX(), 0.f, end.GetZ() - start.GetZ());
          if (delta.IsNormalizable()) {
            heading = delta.AsNormalized();
          }
        }
        CPFAreaLink* const following = link->Data().GetNext();
        const bool hasNext = link != last && following != nullptr;
        const CVector3f start = link->GetTargetPointWR(*mAreas);
        result = hasNext ? SearchSingleArea(start, following->GetSourcePointWR(*mAreas), heading)
                         : SearchSingleArea(start, to, heading);
        if (result != kPSR_Success) {
          break;
        }
        const bool jumps = mHasJumps || link->IsJump();
        isWhole = AppendPath(points, cost);
        cost += mPathCost;
        if (isWhole && hasNext) {
          points.back().SetLink(following->GetTargetArea(), following->GetId());
          if (!(mFlags & 2) || !mInAir) {
            if ((mFlags & 0x100) && first->IsLongJump()) { // the first one's, also here
              points.back().SetType(CPathPoint::kPT_LongJump);
              cost += mLongJumpCost;
            } else if (following->IsJump()) {
              points.back().SetType(CPathPoint::kPT_Jump);
              cost += mJumpCost;
            }
          }
        }
        hasJumps |= jumps;
        hasObstructions |= mHasObstructions;
        hasStepsUp |= mHasStepsUp;
        hasAirRegions |= mHasAirRegions;
        link = link == last ? nullptr : following;
      }
      mArea = ownArea;
      if (result == kPSR_Success && cost < bestCost) {
        mResult = kPSR_Success;
        mWayPoints = points;
        mPathCost = cost;
        mHasJumps = hasJumps;
        mHasObstructions = hasObstructions;
        mHasStepsUp = hasStepsUp;
        xc83_ = true;
        mHasAirRegions = hasAirRegions;
        SmoothMultiAreaPath(*area, *first);
        return mResult;
      }
    }
  }

  mResult = bestResult;
  mWayPoints = bestPoints;
  mPathCost = bestCost;
  mHasJumps = bestHasJumps;
  mHasObstructions = bestHasObstructions;
  mHasStepsUp = bestHasStepsUp;
  mHasAirRegions = bestHasAirRegions;
  xc83_ = false;
  return mResult;
}

inline CPathPoint::EType CPathFindSearch::GetWayTo(const CPFRegion& region, bool isObstructed) const {
  const uint flags = mFlags & region.GetFlags();
  if (flags & 0x100) {
    return CPathPoint::kPT_LongJump;
  }
  if (flags & 8) {
    return CPathPoint::kPT_Jump;
  }
  if (flags & 0x10) {
    return CPathPoint::kPT_StepUp;
  }
  return isObstructed ? CPathPoint::kPT_Obstruction : CPathPoint::kPT_Walk;
}

EPathSearchResult CPathFindSearch::SearchSingleArea(const CVector3f& from, const CVector3f& to,
                                                    const rstl::optional_object< CVector3f >& direction) {
  ResetPath();
  CPFArea* area = Area();
  if (area == nullptr || area->GetNumRegions() > 8192) {
    return mResult = kPSR_InvalidArea;
  }
  if (close_enough(from, to, 0.0001f)) {
    mWayPoints.push_back(MakePoint(ToArea(*area, from), -1, -1, CPathPoint::kPT_Walk, 0.f));
    return mResult = kPSR_Success;
  }

  CVector3f source = GetSearchAdjustedPointAR(*area, from);
  CVector3f dest = GetSearchAdjustedPointAR(*area, to);
  rstl::optional_object< CVector3f > localDirection;
  if (direction.valid()) {
    localDirection = area->GetTransform().TransposeRotate(*direction);
  }
  TPoints points;

  uint sourceFlags = mFlags;
  if (!(sourceFlags & 2) || !mInAir) {
    sourceFlags &= ~0x18u;
  }
  TRegions sources;
  if (FindRegions(*area, sources, source, sourceFlags) == 0) {
    const CVector3f point = area->TransformToAR(from);
    const CAABox box(CVector3f(point.GetX() - mRadius, point.GetY(), point.GetZ() - mRadius),
                     CVector3f(point.GetX() + mRadius, point.GetY() + mHeight, point.GetZ() + mRadius));
    if (area->FindRegionsAR(sources, box, sourceFlags, mCreatureMask, mInAir, mObstructions, mObstructionEntities,
                            mNearGroundCheckFilter, CPFArea::kDR_Unknown1) == 0) {
      CPFRegion* region = FindClosestRegion(*area, point, sourceFlags, mMaxSearchRadiusOutsideRegion);
      if (region == nullptr) {
        return mResult = kPSR_NoSourcePoint;
      }
      const CVector3f& closest = area->GetClosestPoint();
      if (!(sourceFlags & 2) && !(closest.GetY() - point.GetY() < mMaxStepUp)) {
        return mResult = kPSR_NoSourcePoint;
      }
      if ((sourceFlags & 6) && mInAir) {
        points.push_back(MakePoint(source, -1, region->GetIndex(), CPathPoint::kPT_Walk, 0.f));
      }
      sources.push_back(region);
      source = area->GetClosestPoint();
    }
  }

  uint destFlags = mFlags;
  if (!(destFlags & 2) || !mInAir) {
    destFlags &= ~0x18u;
  }
  const CVector3f goal = dest;
  bool goalIsOutside = false;
  TRegions dests;
  if (FindRegions(*area, dests, dest, destFlags) == 0) {
    CPFRegion* region = FindClosestRegion(*area, area->TransformToAR(to), destFlags, mMaxSearchRadiusOutsideRegion);
    if (region == nullptr) {
      return mResult = kPSR_NoDestPoint;
    }
    goalIsOutside = (destFlags & 6) && mInAir;
    dests.push_back(region);
    dest = area->GetClosestPoint();
  }

  TRegions usefulSources;
  TRegions usefulDests;
  bool isReachable = false;
  for (int i = 0; i < sources.size(); ++i) {
    for (int j = 0; j < dests.size(); ++j) {
      if (sources[i] == dests[j]) {
        const int region = dests[j]->GetIndex();
        if (!MovesInAir()) {
          sources[i]->DropToGround(source);
          dests[j]->DropToGround(dest);
        }
        mPathCost = (dest - source).Magnitude();
        mWayPoints.push_back(MakePoint(source, -1, region, CPathPoint::kPT_Walk, 0.f));
        if (!close_enough(source, dest, 0.0001f)) {
          mWayPoints.push_back(MakePoint(dest, -1, region, CPathPoint::kPT_Walk, mPathCost));
        }
        if (goalIsOutside && !close_enough(dest, goal, 0.0001f)) {
          mWayPoints.push_back(MakePoint(goal, -1, -1, CPathPoint::kPT_Walk, mPathCost));
        }
        return mResult = kPSR_Success;
      }
      if (PathExists(*area, *sources[i], *dests[j], mFlags)) {
        isReachable = true;
        int k = usefulSources.size();
        while (k > 0 && usefulSources[k - 1] != sources[i]) {
          --k;
        }
        if (k == 0) {
          usefulSources.push_back(sources[i]);
        }
        k = usefulDests.size();
        while (k > 0 && usefulDests[k - 1] != dests[j]) {
          --k;
        }
        if (k == 0) {
          usefulDests.push_back(dests[j]);
        }
      }
    }
  }
  if (!isReachable) {
    return mResult = kPSR_NoPath;
  }
  if (!Search(*area, usefulSources, source, usefulDests, dest, localDirection)) {
    CacheFailedPathSearch(*area, usefulSources, usefulDests);
    return mResult = kPSR_NoPath;
  }

  CPFRegion* const first = usefulSources[0];
  CPFRegion* const last = usefulDests[0];
  CPFRegion* step = last;
  do {
    CPFRegion* const parent = step->Data()->GetParent();
    parent->Data()->SetNext(step);
    step = parent;
  } while (step != first);
  do {
    CPFRegion* const next = step->Data()->GetNext();
    step->Data()->SetParentLink(next->Data()->GetParentLink());
    step = next;
  } while (step != last);
  if (!MovesInAir()) {
    first->DropToGround(source);
    last->DropToGround(dest);
  }

  const float halfHeight = mHeight * 0.5f;
  if (mBuilder == kPFB_Unknown0) {
    TEdges edges;
    const CPFNode start(source);
    for (CPFRegion* region = first; region != nullptr && region != last && edges.size() < edges.capacity();) {
      const CPFLink& link = region->GetLink(region->Data()->GetParentLink());
      CPFRegion* const next = region->Data()->GetNext();
      AddVirtualFunnelEdge(*region, link, mRadiusToExterior, start, edges);
      CVector3f left = CVector3f::skZeroVector;
      CVector3f right = CVector3f::skZeroVector;
      region->GetAdjustedLinkPoints(link, left, right, mRadiusToExterior, mIgnorableObstructions,
                                    mObstructionEntities);
      const uint flags = mFlags & (region->GetFlags() | next->GetFlags());
      int mode = (flags & 8) ? 1 : xc7c_;
      if ((mFlags & 2) && ((next->GetFlags() ^ region->GetFlags()) & 2)) {
        mode = 1;
      }
      const bool obstructed = next->HasAnyObstruction(mIgnorableObstructions, mObstructionEntities);
      const CPathPoint::EType type = GetWayTo(*next, obstructed);
      if (edges.size() < edges.capacity()) {
        const float cost = next->Data()->GetG();
        edges.push_back(CPathEdge(MakePoint(left, -1, next->GetIndex(), type, cost),
                                  MakePoint(right, -1, next->GetIndex(), type, cost), edges.size(),
                                  mode == 1 || (flags & 0x10) || obstructed));
      }
      region = next;
    }
    if (edges.size() < edges.capacity()) {
      const CPathPoint point = MakePoint(dest, -1, last->GetIndex(), CPathPoint::kPT_Walk, mPathCost);
      edges.push_back(CPathEdge(point, point, edges.size(), xc7c_ == 1));
    }
    if (edges.size() < edges.capacity() && goalIsOutside) {
      const CPathPoint point = MakePoint(goal, -1, -1, CPathPoint::kPT_Walk, mPathCost);
      edges.push_back(CPathEdge(point, point, edges.size(), xc7c_ == 1));
    }
    points.push_back(MakePoint(source, -1, first->GetIndex(), CPathPoint::kPT_Walk, 0.f));
    BuildFunnelPath(edges, 0, points.back().GetPointWR(), points);
    PatchForcedFunnelPoints(edges, points);
    if ((mFlags & 2) && mInAir && !close_enough(points.back().GetPoint(), dest, 0.0001f) &&
        points.size() < points.capacity()) {
      points.push_back(MakePoint(dest, -1, last->GetIndex(), CPathPoint::kPT_Walk, mPathCost));
    }
  } else if (mBuilder == kPFB_LinkMidPoints) {
    points.push_back(MakePoint(source, -1, first->GetIndex(), CPathPoint::kPT_Walk, 0.f));
    for (CPFRegion* region = first; region != nullptr && region != last && points.size() < points.capacity();) {
      const CPFLink& link = region->GetLink(region->Data()->GetParentLink());
      CPFRegion* const next = region->Data()->GetNext();
      CVector3f point = region->GetLinkMidPoint(link);
      if (MovesInAir()) {
        const float height = CMath::FastMin(region->GetHeight(), next->GetHeight());
        point.SetY(CMath::Clamp(halfHeight + point.GetY(), dest.GetY(), point.GetY() + (height - halfHeight)));
      }
      const bool obstructed = next->HasAnyObstruction(mIgnorableObstructions, mObstructionEntities);
      points.push_back(
          MakePoint(point, -1, next->GetIndex(), GetWayTo(*next, obstructed), next->Data()->GetG()));
      region = next;
    }
    if (points.size() < points.capacity()) {
      points.push_back(MakePoint(dest, -1, last->GetIndex(), CPathPoint::kPT_Walk, mPathCost));
    }
    if (goalIsOutside && points.size() < points.capacity()) {
      points.push_back(MakePoint(goal, -1, -1, CPathPoint::kPT_Walk, mPathCost));
    }
    for (int pass = 0; pass < 2; ++pass) {
      CPFRegion* region = first;
      for (int i = 1; i < points.size() - 1; ++i) {
        const CPFLink& link = region->GetLink(region->Data()->GetParentLink());
        CPFRegion* const next = region->Data()->GetNext();
        const CVector3f before = points[i - 1].GetPoint();
        const CVector3f after = points[i + 1].GetPoint();
        if (MovesInAir()) {
          points[i].SetPoint(region->FitThroughLink3d(before, link, after, mRadius,
                                                      CMath::FastMin(region->GetHeight(), next->GetHeight()),
                                                      halfHeight));
        } else {
          points[i].SetPoint(region->FitThroughLink2d(before, link, after, mRadius));
        }
        region = next;
      }
    }
  }

  for (int i = 0; i < points.size(); ++i) {
    const CPathPoint& point = points[i];
    if (i != points.size() - 1 && close_enough(point.GetPoint(), points[i + 1].GetPoint(), 0.0001f) &&
        point.GetType() == points[i + 1].GetType() && !point.IsJump() &&
        point.GetType() != CPathPoint::kPT_Obstruction) {
      continue;
    }
    mWayPoints.push_back(point);
    switch (point.GetType()) {
    case CPathPoint::kPT_Jump:
    case CPathPoint::kPT_LongJump:
      mHasJumps = true;
      break;
    case CPathPoint::kPT_Obstruction:
      mHasObstructions = true;
      break;
    case CPathPoint::kPT_StepUp:
      mHasStepsUp = true;
      break;
    default:
      break;
    }
    if (!mHasAirRegions) {
      if (const CPFRegion* region = point.GetRegion()) {
        mHasAirRegions = (region->GetFlags() >> 1) & 1;
      }
    }
  }
  EnsureMinimumJumpLengths();
  return mResult = kPSR_Success;
}

void CPathFindSearch::CalculatePathLength() {
  mPathLength = 0.f;
  for (int i = 0; i < mWayPoints.size() - 1; ++i) {
    const CVector3f next = mWayPoints[i + 1].GetPointWR();
    mPathLength += (next - mWayPoints[i].GetPointWR()).Magnitude();
  }
}

void CPathFindSearch::SetIgnorableObstructionFlags(const TObstructions& obstructions) {
  mIgnorableObstructions = obstructions;
  mObstructions = TObstructions(uchar(mObstructions.GetBits() | obstructions.GetBits()));
}

CVector3f CPathFindSearch::GetSearchAdjustedPointAR(const CPFArea& area, const CVector3f& point) const {
  return GetSearchAdjustedPointAR(area, point, mFlags, mInAir);
}

CPFArea* CPathFindSearch::CPFAreaFromPointWR(const CVector3f& point, AreaSearchMode mode) const {
  const rstl::vector< CPFArea* >& areas = mAreas->GetAreas();
  CPFArea* best = nullptr;
  float bestDistance = __FLT_MAX__;
  for (int i = 0; i < areas.size(); ++i) {
    float height = 0.f;
    if (GetHeightOfPointAboveMesh(*areas[i], point, height, mObstructions, 0.f, 0, 0) == kPSR_Success) {
      const float distance = __builtin_fabsf(height);
      if (best == nullptr || distance < bestDistance) {
        best = areas[i];
        bestDistance = distance;
      }
    }
  }
  if (mode == kAS_Closest && best == nullptr) {
    bestDistance = __FLT_MAX__;
    for (int i = 0; i < areas.size(); ++i) {
      CPFArea* area = areas[i];
      const CVector3f local = area->TransformToAR(point);
      if (FindClosestRegion(*area, local, mFlags, 10.f) != nullptr) {
        const float distance = (area->GetClosestPoint() - local).MagSquared();
        if (distance < bestDistance) {
          best = area;
          bestDistance = distance;
        }
      }
    }
  }
  return best;
}

CVector3f CPathFindSearch::GetSearchAdjustedPointWR(const CVector3f& point) const {
  return GetSearchAdjustedPointWR(point, mFlags, mInAir);
}

EPathSearchResult CPathFindSearch::PathExists(CPFArea& area, const TRegions& from, const TRegions& to,
                                              uint flags) const {
  for (int i = 0; i < from.size(); ++i) {
    for (int j = 0; j < to.size(); ++j) {
      if (from[i] == to[j] || PathExists(area, *from[i], *to[j], flags)) {
        return kPSR_Success;
      }
    }
  }
  return kPSR_NoPath;
}

void CPathFindSearch::SmoothMultiAreaPath(CPFArea& area, const CPFAreaLink& link) {
  if (mBuilder == kPFB_Unknown0) {
    SmoothMultiAreaFunnelPath(area, link);
  }
}

void CPathFindSearch::SmoothMultiAreaFunnelPath(CPFArea& area, const CPFAreaLink& link) {
  if (mAreas->AreaById(link.GetTargetArea()) == nullptr) {
    return;
  }
  const CVector3f source = link.GetSourcePointWR(*mAreas);
  const CVector3f target = link.GetTargetPointWR(*mAreas);
  const CVector3f way(target.GetX() - source.GetX(), 0.f, target.GetZ() - source.GetZ());
  const float halfWidth = CMath::FastMax(0.f, link.GetWidth() * 0.5f - mRadius);
  if (!way.IsNormalizable()) {
    return;
  }
  const CVector3f forward = way.AsNormalized();
  const CVector3f side = CVector3f::Cross(forward, CVector3f::skUpVector);
  TEdges edges;
  for (int i = 1; i < mWayPoints.size() - 1; ++i) {
    const CPathPoint& point = mWayPoints[i];
    if (point.GetType() >= CPathPoint::kPT_Jump && point.GetType() <= CPathPoint::kPT_LongJump) {
      edges.push_back(CPathEdge(point, point, edges.size(), true));
    } else if (point.GetLink() == link.GetId() || mWayPoints[i - 1].GetLink() == link.GetId()) {
      CPathPoint left = point;
      left.SetPointWR(point.GetPointWR() - side * halfWidth);
      CPathPoint right = point;
      right.SetPointWR(point.GetPointWR() + side * halfWidth);
      if (point.GetLinkArea() != -1 && edges.size() != 0) {
        AddVirtualEdgeOutofAreaLink(link, left, right, edges.back().GetLeft().GetPointWR(), side, -forward, edges);
      }
      edges.push_back(CPathEdge(left, right, edges.size(), true));
      if (mWayPoints[i - 1].GetLinkArea() != -1) {
        AddVirtualEdgeOutofAreaLink(link, left, right, mWayPoints[i + 1].GetPointWR(), side, forward, edges);
      }
    } else {
      const bool inArea = point.GetArea() == area.GetIndex();
      const CVector3f out = inArea ? -forward : forward;
      const CVector3f offset = point.GetPointWR() - (inArea ? source : target);
      if (!(CVector3f::Dot(out, offset) <= link.GetLength() &&
            __builtin_fabsf(CVector3f::Dot(offset, side)) <= link.GetWidth() * 0.5f)) {
        edges.push_back(CPathEdge(point, point, edges.size(), xc7c_ == 1));
      }
    }
  }
  edges.push_back(CPathEdge(mWayPoints.back(), mWayPoints.back(), edges.size(), xc7c_ == 1));
  TPoints points;
  const CVector3f apex = mWayPoints[0].GetPointWR();
  points.push_back(mWayPoints[0]);
  BuildFunnelPath(edges, 0, apex, points);
  PatchForcedFunnelPoints(edges, points);
  mWayPoints = points;
}

void CPathFindSearch::AddVirtualEdgeOutofAreaLink(const CPFAreaLink& link, const CPathPoint& left,
                                                  const CPathPoint& right, const CVector3f& point,
                                                  const CVector3f& side, const CVector3f& direction,
                                                  TEdges& edges) const {
  const CVector3f outerLeft = left.GetPointWR() - side * mRadius;
  const CUnitVector3f toLeft(-side);
  if (CVector3f::Dot(toLeft, point) >= CVector3f::Dot(outerLeft, toLeft)) {
    const CPFArea& area = *mAreas->GetAreaById(left.GetArea());
    const CVector3f a = ToArea(area, outerLeft + direction * mRadius);
    const CVector3f b = ToArea(area, outerLeft + direction * link.GetLength());
    const int index = edges.size();
    edges.push_back(CPathEdge(
        CPathPoint(mAreas, left.GetArea(), a, index, -1, CPathPoint::kPT_Walk, -1, -1, left.GetCost()),
        CPathPoint(mAreas, left.GetArea(), b, index, -1, CPathPoint::kPT_Walk, -1, -1, left.GetCost()), index,
        xc7c_ == 1));
    return;
  }
  const CVector3f outerRight = right.GetPointWR() + side * mRadius;
  const CUnitVector3f toRight(side);
  if (CVector3f::Dot(toRight, point) >= CVector3f::Dot(outerRight, toRight)) {
    const CPFArea& area = *mAreas->GetAreaById(right.GetArea());
    const CVector3f a = ToArea(area, outerRight + direction * link.GetLength());
    const CVector3f b = ToArea(area, outerRight + direction * mRadius);
    const int index = edges.size();
    edges.push_back(CPathEdge(
        CPathPoint(mAreas, right.GetArea(), a, index, -1, CPathPoint::kPT_Walk, -1, -1, right.GetCost()),
        CPathPoint(mAreas, right.GetArea(), b, index, -1, CPathPoint::kPT_Walk, -1, -1, right.GetCost()), index,
        xc7c_ == 1));
  }
}

void CPathFindSearch::BuildFunnelPath(const TEdges& edges, int index, const CVector3f& apex, TPoints& points) const {
  if (index >= edges.size()) {
    return;
  }
  if (edges[index].IsForced()) {
    CPathPoint point = edges[index].GetLeft();
    point.SetForced(true);
    AddFunnelPathPoint(edges, points, point, edges[index]);
  }
  CPathPoint left = edges[index].GetLeft();
  CPathPoint right = edges[index].GetRight();
  CVector2f toLeft = Flat(left.GetPointWR() - apex);
  CVector2f toRight = Flat(right.GetPointWR() - apex);
  if (toLeft.MagSquared() < 1e-14f * 1e-14f || toRight.MagSquared() < 1e-14f * 1e-14f) {
    BuildFunnelPath(edges, index + 1, apex, points);
    return;
  }
  if (__builtin_fabsf(toLeft.GetX() * toRight.GetY() - toLeft.GetY() * toRight.GetX()) < 0.00001f &&
      index + 1 < edges.size()) {
    if (!(CVector2f::Dot(toLeft, toRight) <= 0.f)) {
      const CPathPoint& nearer = toLeft.MagSquared() < toRight.MagSquared() ? left : right;
      AddFunnelPathPoint(edges, points, nearer, edges[index]);
      BuildFunnelPath(edges, index + 1, nearer.GetPointWR(), points);
    } else {
      BuildFunnelPath(edges, index + 1, apex, points);
    }
    return;
  }

  float leftWinding = toLeft.GetX() * toRight.GetY() - toLeft.GetY() * toRight.GetX();
  float rightWinding = toLeft.GetY() * toRight.GetX() - toLeft.GetX() * toRight.GetY();
  int leftIndex = index;
  int rightIndex = index;
  for (int i = index; i < edges.size(); ++i) {
    const int next = i + 1;
    if (next >= edges.size()) {
      AddFunnelPathPoint(edges, points, left, edges[leftIndex]);
      return;
    }
    const CPathEdge& edge = edges[next];
    const CPathPoint nextLeft = edge.GetLeft();
    const CVector2f toNextLeft = Flat(nextLeft.GetPointWR() - apex);
    if (toNextLeft.MagSquared() < 1e-14f * 1e-14f) {
      BuildFunnelPath(edges, leftIndex + 1, apex, points);
      return;
    }
    const float newLeftWinding = toRight.GetY() * toNextLeft.GetX() + -toRight.GetX() * toNextLeft.GetY();
    if (leftWinding * newLeftWinding <= 0.f) {
      AddFunnelPathPoint(edges, points, right, edges[rightIndex]);
      BuildFunnelPath(edges, rightIndex + 1, right.GetPointWR(), points);
      return;
    }
    float across = toRight.GetY() * toLeft.GetX() - toRight.GetX() * toLeft.GetY();
    if ((toRight.GetX() * toNextLeft.GetY() - toRight.GetY() * toNextLeft.GetX()) * -across >= 0.f &&
        across * (toLeft.GetX() * toNextLeft.GetY() - toLeft.GetY() * toNextLeft.GetX()) >= 0.f) {
      left = nextLeft;
      toLeft = toNextLeft;
      leftIndex = next;
      leftWinding = newLeftWinding;
    }
    if (edge.IsForced()) {
      CPathPoint point = edge.GetLeft();
      point.SetPointWR((edge.GetLeft().GetPointWR() + edge.GetRight().GetPointWR()) * 0.5f);
      point.SetForced(true);
      AddFunnelPathPoint(edges, points, point, edge);
    }

    const CPathPoint nextRight = edge.GetRight();
    const CVector2f toNextRight = Flat(nextRight.GetPointWR() - apex);
    if (toNextRight.MagSquared() < 1e-14f * 1e-14f) {
      BuildFunnelPath(edges, rightIndex + 1, apex, points);
      return;
    }
    const float newRightWinding = toLeft.GetY() * toNextRight.GetX() + -toLeft.GetX() * toNextRight.GetY();
    if (rightWinding * newRightWinding <= 0.f) {
      AddFunnelPathPoint(edges, points, left, edges[leftIndex]);
      BuildFunnelPath(edges, leftIndex + 1, left.GetPointWR(), points);
      return;
    }
    across = toRight.GetY() * toLeft.GetX() - toRight.GetX() * toLeft.GetY();
    if ((toRight.GetX() * toNextRight.GetY() - toRight.GetY() * toNextRight.GetX()) * -across >= 0.f &&
        across * (toLeft.GetX() * toNextRight.GetY() - toLeft.GetY() * toNextRight.GetX()) >= 0.f) {
      right = nextRight;
      toRight = toNextRight;
      rightIndex = next;
      rightWinding = newRightWinding;
    }
    if (edge.IsForced()) {
      CPathPoint point = edge.GetLeft();
      point.SetPointWR((edge.GetLeft().GetPointWR() + edge.GetRight().GetPointWR()) * 0.5f);
      point.SetForced(true);
      AddFunnelPathPoint(edges, points, point, edge);
    }
  }
}

void CPathFindSearch::PatchForcedFunnelPoints(const TEdges& edges, TPoints& points) const {
  for (int i = 1; i < points.size() - 1; ++i) {
    CPathPoint& point = points[i];
    if (point.IsForced() && point.GetEdge() >= 0) {
      int next = i + 1;
      while (next < points.size() && points[next].IsForced()) {
        ++next;
      }
      if (next >= points.size()) {
        return;
      }
      const CVector3f before = points[i - 1].GetPointWR();
      const CVector3f after = points[next].GetPointWR();
      point.SetPointWR(edges[point.GetEdge()].CalculateClosestPoint(before, after));
      point.SetForced(false);
    }
  }
}

bool CPathFindSearch::PathExists(CPFArea& area, const CPFRegion& from, const CPFRegion& to, uint flags) const {
  for (TFailedSearches::const_iterator it = mFailedSearches.begin(); it != mFailedSearches.end(); ++it) {
    if (it->mFrom == from.GetIndex() && it->mTo == to.GetIndex() && it->mFlags == flags &&
        area.GetTick() - it->mTick < 31) {
      return false;
    }
  }
  return area.PathExists(&from, &to, flags, SJumpHeightInfo(mMaxJumpUp, mMaxJumpDown));
}

namespace {
// Moves the centers of regions and puts them back at the end.
class CCentroidMover {
public:
  inline CCentroidMover() {}
  inline ~CCentroidMover() {
    for (int i = 0; i < mRegions.size(); ++i) {
      mRegions[i]->SetCentroid(mCentroids[i]);
    }
  }
  inline void Move(CPFRegion* region, const CVector3f& centroid) {
    mRegions.push_back(region);
    mCentroids.push_back(region->GetCentroid());
    region->SetCentroid(centroid);
  }

private:
  CPFArea::TRegions mRegions;
  rstl::reserved_vector< CVector3f, 64 > mCentroids;
};
} // namespace

bool CPathFindSearch::Search(CPFArea& area, TRegions& fromRegions, const CVector3f& from, TRegions& toRegions,
                             const CVector3f& to, const rstl::optional_object< CVector3f >& direction) {
  CPFRegionIdSet& closed = area.ClosedSet();
  CPFRegionOpenList& open = area.OpenList();
  closed.Clear();
  open.Clear();
  CCentroidMover movedDests;
  for (int i = 0; i < toRegions.size(); ++i) {
    movedDests.Move(toRegions[i], to);
  }
  CCentroidMover movedSources;
  const float distance = (to - from).Magnitude();
  for (int i = 0; i < fromRegions.size(); ++i) {
    movedSources.Move(fromRegions[i], from);
    fromRegions[i]->Data()->Setup(nullptr, -1, from, 0.f, distance);
    open.Push(fromRegions[i]);
  }

  for (int count = 0;; ++count) {
    CPFRegion* region = open.Pop();
    if (region == nullptr || count == 300) {
      return false;
    }
    closed.Add(region->GetIndex());
    if (region->HasAnyObstruction(mObstructions, mObstructionEntities)) {
      if (region->GetFlags() & 0x20) {
        return false;
      }
      continue;
    }
    for (int i = 0; i < toRegions.size(); ++i) {
      if (toRegions[i] == region) {
        mPathCost = region->Data()->GetG() + (to - region->Data()->GetPoint()).Magnitude();
        toRegions.clear();
        toRegions.push_back(region);
        while (region->Data()->GetParent() != nullptr) {
          region = region->Data()->GetParent();
        }
        fromRegions.clear();
        fromRegions.push_back(region);
        return true;
      }
    }

    const CPFRegionData& data = *region->Data();
    for (int i = 0; i < region->GetNumLinks(); ++i) {
      const CPFLink& link = region->GetLink(i);
      CPFRegion* next = area.GetRegion(link.GetRegion());
      if (next == data.GetParent() || next->GetHeight() < mHeight ||
          !region->CanFitThroughLink(area, link, mRadius, mObstructions, mObstructionEntities)) {
        continue;
      }
      const uint flags = next->GetFlags();
      if ((mFlags & flags & 0xffff) == 0 || (mCreatureMask & (flags >> 16)) == 0) {
        continue;
      }
      float extra = 0.f;
      if (next->HasAnyObstruction(mIgnorableObstructions, mObstructionEntities)) {
        extra += mObstructionCost;
      }
      if ((flags & 0x18) && !(mFlags & 2)) {
        bool isWithinReach = (flags & mFlags & 0x10) &&
                             __builtin_fabsf(region->GetLinkHeightDelta(link)) <= mMaxStepUp + 0.001f;
        if (!isWithinReach && (flags & 8) && (mFlags & 8)) {
          const float delta = region->GetLinkHeightDelta(link);
          isWithinReach = delta >= -mMaxJumpDown && delta <= mMaxJumpUp;
        }
        if (!isWithinReach) {
          continue;
        }
      }
      if (!(mFlags & 2) || !mInAir) {
        const uint common = flags & mFlags;
        if ((common & 0x100) && !(region->GetFlags() & 0x100)) {
          extra += mLongJumpCost;
        } else if ((common & 8) && !(region->GetFlags() & 8)) {
          extra += mJumpCost;
        }
      }
      const CVector3f point = region->FitThroughLink2d(data.GetPoint(), link, to, mRadiusToExterior);
      const CVector3f way = point - data.GetPoint();
      if (mTurnCost > 0.f && data.GetParent() == nullptr && direction.valid() &&
          CVector2f::IsAngleBetweenLessThanUsingCos(CVector2f(-way.GetX(), -way.GetZ()), Flat(*direction), 0.70711f)) {
        extra += mTurnCost;
      }
      if (mPositionToAvoid.mPosition.valid()) {
        extra += AvoidanceCost(data.GetPoint(), point);
      }

      float g = data.GetG() + (extra + FastSqrtF(way.MagSquared()));
      const float h = FastSqrtF((to - point).MagSquared());
      if ((closed.Test(next->GetIndex()) || open.Test(next)) && next->Data()->GetCost() <= g + h) {
        continue;
      }
      const uint avoidance = next->Data()->GetAvoidanceFlags() & mAvoidanceFilter;
      const uint here = region->Data()->GetAvoidanceFlags() & mAvoidanceFilter;
      if (avoidance & 1) {
        g += mAvoidanceCost;
      }
      if ((avoidance & 2) && !(here & 2)) {
        g += (mTurnCost * 0.5f + (mJumpCost + mJumpCost)) *
             static_cast< float >(static_cast< uint >(area.GetReservationCountForRegion(next->GetIndex())));
      }
      if ((avoidance & 4) && !(here & 4)) {
        g += mObstructionCost;
      }
      if (avoidance & 0x80) {
        g += mReservedCost;
      }
      if (!next->HasChildren()) {
        if (open.Test(next)) {
          open.Pop(next);
        } else {
          closed.Remove(next->GetIndex());
        }
        next->Data()->Setup(region, i, point, g, h);
        open.Push(next);
      } else {
        rstl::vector< rstl::ncrc_ptr< CPFRegion > > leaves;
        leaves.reserve(area.GetNumDynamicRegions());
        next->GetLeafRegions(leaves);
        for (int j = 0; j < leaves.size(); ++j) {
          CPFRegion* leaf = leaves[j].get();
          const int leafLink = leaf->GetOverlappingLink(link, *region, mRadius);
          if (leafLink == -1 || leaf == data.GetParent()) {
            continue;
          }
          float leafExtra = 0.f;
          if (leaf->HasAnyObstruction(mIgnorableObstructions, mObstructionEntities)) {
            leafExtra = mObstructionCost;
          }
          const CVector3f leafPoint =
              leaf->FitThroughLink2d(data.GetPoint(), leaf->GetLink(leafLink), to, mRadiusToExterior);
          const float g = leafExtra + (data.GetG() + (leafPoint - data.GetPoint()).Magnitude());
          const float h = FastSqrtF((to - leafPoint).MagSquared());
          if ((closed.Test(leaf->GetIndex()) || open.Test(leaf)) && leaf->Data()->GetCost() <= g + h) {
            continue;
          }
          if (open.Test(leaf)) {
            open.Pop(leaf);
          } else {
            closed.Remove(leaf->GetIndex());
          }
          leaf->Data()->Setup(region, i, leafPoint, g, h);
          open.Push(leaf);
        }
      }
    }
  }
}

void CPathFindSearch::CacheFailedPathSearch(CPFArea& area, TRegions& from, TRegions& to) {
  ClearOldPriorFailedSearches(area);
  for (int i = 0; i < from.size(); ++i) {
    for (int j = 0; j < to.size(); ++j) {
      SFailedSearch* search = FindFailedPathSearch(from[i]->GetIndex(), to[j]->GetIndex());
      if (search != mFailedSearches.end()) {
        search->mTick = area.GetTick();
      } else if (mFailedSearches.size() < mFailedSearches.capacity()) {
        const SFailedSearch failed = {from[i]->GetIndex(), to[j]->GetIndex(), area.GetTick(), mFlags};
        mFailedSearches.push_back(failed);
      }
    }
  }
}

// Whether something stands there that the way has to keep away from.
static inline bool KeepsAway(const CPFNode& node) {
  const CPFNodeData* data = node.Data();
  return data != nullptr && CMath::FastMin(data->GetDynamicRadius(), data->GetStaticRadius()) <= __FLT_EPSILON__;
}

// From a node across the region to its other side.
inline void CPathFindSearch::AddEdgeAcross(const CPFRegion& region, const CPFLink& link, const CPFRegion* parent,
                                           const CPFLink* parentLink, const CPFNode& node, const CVector2f& direction,
                                           float width, bool atLeft, float cost, TEdges& edges) const {
  const CVector3f from = node.GetPos();
  CVector3f hit = from;
  if (!region.GetFirstRegionIntersectionPoint(from, direction, hit)) {
    return;
  }
  const CVector3f delta = hit - from;
  const float length = delta.Magnitude();
  if (atLeft && !(length > 0.f)) {
    return;
  }
  const float moved = CMath::FastMin(width, length * 0.5f);
  const CVector3f middle = (from + hit) * 0.5f;
  if ((parent != nullptr && parent->HasIntersectionWithLink(middle, direction, *parentLink)) ||
      region.HasIntersectionWithLink(middle, direction, link)) {
    return;
  }
  const CVector3f inner = delta * (moved / length) + from;
  const int index = edges.size();
  edges.push_back(CPathEdge(MakePoint(atLeft ? inner : hit, index, region.GetIndex(), CPathPoint::kPT_Walk, cost),
                            MakePoint(atLeft ? hit : inner, index, region.GetIndex(), CPathPoint::kPT_Walk, cost),
                            index, xc7c_ == 1));
}

void CPathFindSearch::AddVirtualFunnelEdge(const CPFRegion& region, const CPFLink& link, float width,
                                           const CPFNode& start, TEdges& edges) const {
  if (edges.size() >= edges.capacity() || link.IsOffMesh() || (region.GetFlags() & 8)) {
    return;
  }
  const CPFRegionData& data = *region.Data();
  const float cost = data.GetG();
  const CPFRegion* parent = data.GetParent();
  const CPFLink* parentLink = nullptr;
  const CPFNode* fromLeft = &start;
  const CPFNode* fromRight = &start;
  if (parent != nullptr) {
    parentLink = &parent->GetLink(parent->Data()->GetParentLink());
    fromLeft = &parent->GetNode(parentLink->GetNode());
    fromRight = &parent->GetNode((parentLink->GetNode() + 1) % parent->GetNumNodes());
  }
  const CPFNode& toLeft = region.GetNode(link.GetNode());
  const CPFNode& toRight = region.GetNode((link.GetNode() + 1) % region.GetNumNodes());
  const CVector2f a = Flat(fromLeft->GetPos());
  const CVector2f b = Flat(fromRight->GetPos());
  const CVector2f c = Flat(toLeft.GetPos());
  const CVector2f d = Flat(toRight.GetPos());
  const CVector2f middle1 = 0.5f * CVector2f(a.GetX() + b.GetX(), a.GetY() + b.GetY());
  const CVector2f middle2 = 0.5f * CVector2f(c.GetX() + d.GetX(), c.GetY() + d.GetY());
  CVector2f across(-(middle2.GetY() - middle1.GetY()), middle2.GetX() - middle1.GetX());
  if (!across.IsNormalizable()) {
    return;
  }
  across.Normalize();
  const CVector2f back(-across.GetX(), -across.GetY());
  const bool sameLeft = close_enough(a, c, 0.0001f);
  const bool sameRight = close_enough(b, d, 0.0001f);
  const CVector2f line1(b.GetX() - a.GetX(), b.GetY() - a.GetY());
  const CVector2f line2(d.GetX() - c.GetX(), d.GetY() - c.GetY());
  const float kCos30 = 0.866025f;

  if (KeepsAway(*fromLeft) && NPathFindUtils::IsPointInsideLineSegment(a, middle1, middle2)) {
    if (!CVector2f::IsAngleBetweenLessThanUsingCos(line1, across, kCos30) &&
        !(sameLeft && CVector2f::IsAngleBetweenLessThanUsingCos(line2, across, kCos30))) {
      AddEdgeAcross(region, link, parent, parentLink, *fromLeft, across, width, true, cost, edges);
    }
  } else if (KeepsAway(*fromRight) && NPathFindUtils::IsPointInsideLineSegment(b, middle1, middle2)) {
    if (!CVector2f::IsAngleBetweenLessThanUsingCos(line1, across, kCos30) &&
        !(sameRight && CVector2f::IsAngleBetweenLessThanUsingCos(line2, across, kCos30))) {
      AddEdgeAcross(region, link, parent, parentLink, *fromRight, back, width, false, cost, edges);
    }
  }
  if (edges.size() >= edges.capacity()) {
    return;
  }
  if (KeepsAway(toLeft) && NPathFindUtils::IsPointInsideLineSegment(c, middle1, middle2)) {
    if (!sameLeft && !CVector2f::IsAngleBetweenLessThanUsingCos(line2, across, kCos30)) {
      AddEdgeAcross(region, link, parent, parentLink, toLeft, across, width, true, cost, edges);
    }
  } else if (KeepsAway(toRight) && NPathFindUtils::IsPointInsideLineSegment(d, middle1, middle2)) {
    if (!sameRight && !CVector2f::IsAngleBetweenLessThanUsingCos(line2, across, kCos30)) {
      AddEdgeAcross(region, link, parent, parentLink, toRight, back, width, false, cost, edges);
    }
  }
}

void CPathFindSearch::EnsureMinimumJumpLengths() {
  if (mMinimumJumpDistance2D <= 0.f || !(mFlags & 8)) {
    return;
  }
  if (mWayPoints.size() != 0 && mWayPoints.back().IsJump()) {
    mWayPoints.pop_back();
  }
  for (int i = 0; i < mWayPoints.size() - 2; ++i) {
    if (!mWayPoints[i + 1].IsJump() || mWayPoints[i].IsJump()) {
      continue;
    }
    int last = i + 2;
    for (int j = i + 2; j < mWayPoints.size(); ++j) {
      if (!mWayPoints[j].IsJump()) {
        last = j;
        break;
      }
    }
    CVector3f& start = mWayPoints[i + 1].Point();
    CVector3f& end = mWayPoints[last].Point();
    const CVector3f delta(end.GetX() - start.GetX(), 0.f, end.GetZ() - start.GetZ());
    if (delta.Magnitude() < mMinimumJumpDistance2D && delta.IsNormalizable()) {
      const CVector3f direction = delta.AsNormalized();
      if (end.GetY() > start.GetY()) {
        start.SetX(end.GetX() - mMinimumJumpDistance2D * direction.GetX());
        start.SetZ(end.GetZ() - mMinimumJumpDistance2D * direction.GetZ());
      } else {
        end.SetX(mMinimumJumpDistance2D * direction.GetX() + start.GetX());
        end.SetZ(mMinimumJumpDistance2D * direction.GetZ() + start.GetZ());
      }
    }
  }
}

void CPathFindSearch::AddFunnelPathPoint(const TEdges& edges, TPoints& points, const CPathPoint& point,
                                         const CPathEdge& edge) const {
  const int index = point.GetEdge();
  if (index != -1 && edges[index].IsForced()) {
    for (int i = points.size() - 1; i >= 0; --i) {
      if (points[i].GetEdge() == index) {
        points[i] = point;
        points[i].SetEdgePoints(edges[index].GetLeft().GetPoint(), edges[index].GetRight().GetPoint());
        return;
      }
      if (points[i].GetEdge() < index) {
        break;
      }
    }
  }
  while (points.size() != 0 && points.back().GetEdge() >= index) {
    points.pop_back();
  }
  if (points.size() < points.capacity()) {
    points.push_back(point);
    points.back().SetEdgePoints(edge.GetLeft().GetPoint(), edge.GetRight().GetPoint());
  }
}

CVector3f CPathFindSearch::GetSearchAdjustedPointAR(const CPFArea& area, const CVector3f& point, uint flags,
                                                    bool inAir) {
  return ToArea(area, GetSearchAdjustedPointWR(point, flags, inAir));
}

CVector3f CPathFindSearch::GetSearchAdjustedPointWR(const CVector3f& point, uint flags, bool inAir) {
  CVector3f result = point;
  if ((flags & 6) == 0 || !inAir) {
    result.SetY(result.GetY() + 2.f);
  }
  return result;
}

CPathFindSearch::SHeightAboveMesh CPathFindSearch::GetHeightOfPointAboveMesh(CPFArea& area, const CVector3f& point,
                                                                             float& height, float maxDistance,
                                                                             uint flags, uint creatureMask) const {
  return GetHeightOfPointAboveMesh(area, point, height, mObstructions, maxDistance, flags, creatureMask);
}

EPathSearchResult CPathFindSearch::FindClosestReachableRegionCentroid(const CVector3f& from, CVector3f& point,
                                                                      float maxDistance) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f source = ToArea(*area, from);
  CVector3f dest = ToArea(*area, point);
  if (!MovesInAir()) {
    source.SetY(source.GetY() + 2.f);
    dest.SetY(dest.GetY() + 2.f);
  }
  TRegions regions;
  if (FindRegions(*area, regions, source, mFlags) == 0) {
    CPFRegion* region = FindClosestRegion(*area, source, mFlags, mMaxSearchRadiusOutsideRegion);
    if (region == nullptr) {
      return kPSR_NoSourcePoint;
    }
    regions.push_back(region);
  }
  rstl::optional_object< CVector3f > found = area->FindClosestReachableRegionCentroidAR(
      regions, dest, maxDistance, mFlags, mCreatureMask, mObstructions, mObstructionEntities,
      SJumpHeightInfo(mMaxJumpUp, mMaxJumpDown));
  if (!found.valid()) {
    return kPSR_NoPath;
  }
  found->SetY(found->GetY() + 0.3f);
  point = area->GetTransform() * *found;
  return kPSR_Success;
}

EPathSearchResult CPathFindSearch::FindClosestReachablePoint(const CVector3f& from, CVector3f& point) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  const CVector3f source = ToArea(*area, from);
  const CVector3f dest = ToArea(*area, point);
  CVector3f adjustedSource = source;
  CVector3f adjustedDest = dest;
  if (!MovesInAir()) {
    adjustedSource.SetY(adjustedSource.GetY() + 2.f);
    adjustedDest.SetY(adjustedDest.GetY() + 2.f);
  }
  TRegions sources;
  if (FindRegions(*area, sources, adjustedSource, mFlags) == 0) {
    CPFRegion* region = FindClosestRegion(*area, source, mFlags, mMaxSearchRadiusOutsideRegion);
    if (region == nullptr) {
      return kPSR_NoSourcePoint;
    }
    sources.push_back(region);
  }
  TRegions dests;
  CPFArea::EPointInRegions inRegions = CPFArea::kPI_InRegions;
  if (FindRegions(*area, dests, adjustedDest, mFlags) == 0) {
    CPFRegion* region = FindClosestRegion(*area, dest, mFlags, mMaxSearchRadiusOutsideRegion);
    if (region == nullptr) {
      return kPSR_NoDestPoint;
    }
    dests.push_back(region);
    inRegions = static_cast< CPFArea::EPointInRegions >(0);
  }
  if (PathExists(*area, sources, dests, mFlags) != kPSR_Success) {
    dests.clear();
    const CVector3f reach = CVector3f::skOneVector * mMaxSearchRadiusOutsideRegion;
    inRegions = static_cast< CPFArea::EPointInRegions >(0);
    if (area->FindRegionsAR(dests, CAABox(dest - reach, dest + reach), mFlags, mCreatureMask, mInAir, mObstructions,
                            mObstructionEntities, mNearGroundCheckFilter, CPFArea::kDR_Unknown1) == 0) {
      return kPSR_NoDestPoint;
    }
  }
  rstl::optional_object< CVector3f > found = area->FindClosestReachablePointAR(
      sources, dests, inRegions, dest, mFlags, mCreatureMask, mInAir, mObstructions, mObstructionEntities,
      SJumpHeightInfo(mMaxJumpUp, mMaxJumpDown));
  if (!found.valid()) {
    return kPSR_NoPath;
  }
  found->SetY(found->GetY() + 0.3f);
  point = area->GetTransform() * *found;
  return kPSR_Success;
}

EPathSearchResult CPathFindSearch::PathExists(const CVector3f& from, const CVector3f& to) const {
  return PathExists(from, to, mFlags);
}

EPathSearchResult CPathFindSearch::PathExists(const CVector3f& from, const CVector3f& to, uint flags) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f source = ToArea(*area, from);
  CVector3f dest = ToArea(*area, to);
  if ((flags & 6) == 0 || !mInAir) {
    source.SetY(source.GetY() + 2.f);
    dest.SetY(dest.GetY() + 2.f);
  }
  TRegions sources;
  if (FindRegions(*area, sources, source, flags) == 0) {
    return kPSR_NoSourcePoint;
  }
  TRegions dests;
  if (FindRegions(*area, dests, dest, flags) == 0) {
    return kPSR_NoDestPoint;
  }
  return PathExists(*area, sources, dests, flags);
}

EPathSearchResult CPathFindSearch::OnPath(const CVector3f& point) const {
  return OnPath(point, mFlags, mObstructions, mObstructionEntities, mNearGroundCheckFilter);
}

EPathSearchResult CPathFindSearch::OnPath(const CVector3f& point, uint flags, TObstructions obstructions,
                                          const SPathFindObstructionEntityIdSet& entities,
                                          CPFArea::ENearGroundCheckFilter filter) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f local = ToArea(*area, point);
  if ((flags & 6) == 0 || !mInAir) {
    local.SetY(local.GetY() + 2.f);
  }
  return area->IsPointInRegionsAR(local, flags, mCreatureMask, mInAir, obstructions, entities, filter,
                                  CPFArea::kDR_Unknown1)
             ? kPSR_Success
             : kPSR_NoSourcePoint;
}

EPathSearchResult CPathFindSearch::NearlyOnPath(const CVector3f& point, float maxDistance) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f local = ToArea(*area, point);
  if (!MovesInAir()) {
    local.SetY(local.GetY() + 2.f);
  }
  if (area->IsPointInRegionsAR(local, mFlags, mCreatureMask, mInAir, mObstructions, mObstructionEntities,
                               mNearGroundCheckFilter, CPFArea::kDR_Unknown1) ||
      (maxDistance != 0.f && FindClosestRegion(*area, local, mFlags, maxDistance) != nullptr)) {
    return kPSR_Success;
  }
  return kPSR_NoSourcePoint;
}

SNavMeshRayCastResult CPathFindSearch::NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction,
                                                      float length, float maxDistance) const {
  return NavMeshRayCast(from, direction, length, maxDistance, mRadius, mHeight, mFlags, mObstructions,
                        mObstructionEntities, mNearGroundCheckFilter, -1);
}

SNavMeshRayCastResult CPathFindSearch::NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction,
                                                      float length, float maxDistance, float radius, float height,
                                                      uint flags, TObstructions obstructions,
                                                      const SPathFindObstructionEntityIdSet& entities,
                                                      CPFArea::ENearGroundCheckFilter filter, int areaIndex) const {
  CPFArea* area = areaIndex == -1 ? Area() : mAreas->AreaById(areaIndex);
  if (area == nullptr) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  CVector3f local = GetSearchAdjustedPointAR(*area, from, flags, mInAir);
  CVector2f way = Flat(area->GetTransform().TransposeRotate(direction));
  if (!way.IsNormalizable()) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  way.Normalize();
  CPFRegion* region =
      area->FindClosestRegionAR(local, flags, mCreatureMask, mInAir, CMath::FastMax(5.f, maxDistance), obstructions,
                                entities, filter, CPFArea::kDR_Unknown1);
  if (region == nullptr) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  const float limit = maxDistance + __FLT_EPSILON__;
  if (!(Flat(area->GetClosestPoint() - local).MagSquared() <= limit * limit)) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  local.SetY(local.GetY() - region->PointHeight(local));
  return area->NavMeshRayCast(*region, local, way, length, radius, height, flags, obstructions, entities);
}

SNavMeshRayCastResult CPathFindSearch::NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction,
                                                      float length, int area, float maxDistance) const {
  return NavMeshRayCast(from, direction, length, maxDistance, mRadius, mHeight, mFlags, mObstructions,
                        mObstructionEntities, mNearGroundCheckFilter, area);
}

SNavMeshRayCastResult CPathFindSearch::NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction,
                                                      float length, float maxDistance, uint flags) const {
  return NavMeshRayCast(from, direction, length, maxDistance, mRadius, mHeight, flags, mObstructions,
                        mObstructionEntities, mNearGroundCheckFilter, -1);
}

SNavMeshRayCastResult CPathFindSearch::NavMeshRayCast(const CPFRegion& region, const CVector3f& from,
                                                      const CUnitVector3f& direction, float length, float radius,
                                                      float height, uint flags, TObstructions obstructions,
                                                      const SPathFindObstructionEntityIdSet& entities) const {
  const CPFArea* area = Area();
  if (area == nullptr) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  CVector3f local = GetSearchAdjustedPointAR(*area, from, flags, mInAir);
  CVector2f way = Flat(area->GetTransform().TransposeRotate(direction));
  if (!way.IsNormalizable()) {
    return SNavMeshRayCastResult(from, -1, true);
  }
  way.Normalize();
  local.SetY(local.GetY() - region.PointHeight(local));
  return area->NavMeshRayCast(region, local, way, length, radius, height, flags, obstructions, entities);
}

CPathFindSearch::SHeightAboveMesh CPathFindSearch::GetHeightOfPointAboveMesh(const CVector3f& point, float& height,
                                                                             float maxDistance, uint flags,
                                                                             uint creatureMask) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return SHeightAboveMesh(kPSR_InvalidArea, 0.f, -1);
  }
  return GetHeightOfPointAboveMesh(*area, point, height, mObstructions, maxDistance, flags, creatureMask);
}

CPathFindSearch::SHeightAboveMesh CPathFindSearch::GetHeightOfPointAboveMesh(const CVector3f& point, float& height,
                                                                             TObstructions obstructions,
                                                                             float maxDistance, uint flags,
                                                                             uint creatureMask) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return SHeightAboveMesh(kPSR_InvalidArea, 0.f, -1);
  }
  return GetHeightOfPointAboveMesh(*area, point, height, obstructions, maxDistance, flags, creatureMask);
}

CPathFindSearch::SHeightAboveMesh CPathFindSearch::GetHeightOfPointAboveMesh(CPFArea& area, const CVector3f& point,
                                                                             float& height,
                                                                             TObstructions obstructions,
                                                                             float maxDistance, uint flags,
                                                                             uint creatureMask) const {
  if (flags == 0) {
    flags = mFlags;
  }
  if (creatureMask == 0) {
    creatureMask = mCreatureMask;
  }
  CVector3f local = ToArea(area, point);
  float offset = 0.f;
  if ((flags & 6) == 0 || !mInAir) {
    local.SetY(local.GetY() + 2.f);
    offset = -2.f;
  }
  TRegions regions;
  if (area.FindRegionsAR(regions, local, flags, creatureMask, mInAir, obstructions, mObstructionEntities,
                         mNearGroundCheckFilter, CPFArea::kDR_Unknown1) == 0) {
    if (maxDistance == 0.f) {
      local = ToArea(area, point);
      local.SetY(local.GetY() + 8.f);
      if (area.FindRegionsAR(regions, local, flags, creatureMask, mInAir, obstructions, mObstructionEntities,
                             mNearGroundCheckFilter, CPFArea::kDR_Unknown1) == 0) {
        return SHeightAboveMesh(kPSR_NoSourcePoint, 0.f, -1);
      }
      offset = -8.f;
    } else {
      CPFRegion* region =
          area.FindClosestRegionAR(local, flags, creatureMask, mInAir, maxDistance, obstructions,
                                   mObstructionEntities, mNearGroundCheckFilter, CPFArea::kDR_Unknown1);
      if (region == nullptr) {
        return SHeightAboveMesh(kPSR_NoSourcePoint, 0.f, -1);
      }
      regions.push_back(region);
      const rstl::optional_object< CVector3f > found = area.FindClosestReachableRegionCentroidAR(
          regions, local, maxDistance, flags, creatureMask, obstructions, mObstructionEntities,
          SJumpHeightInfo(mMaxJumpUp, mMaxJumpDown));
      if (!found.valid()) {
        return SHeightAboveMesh(kPSR_NoPath, 0.f, -1);
      }
      local = *found;
    }
  }
  int index = -1;
  for (int i = 0; i < regions.size(); ++i) {
    const float current = regions[i]->PointHeight(local);
    if (i == 0 || (height < 0.f && current > height) || (current < height && current > 0.f && height > 0.f)) {
      height = current;
      index = regions[i]->GetIndex();
    }
  }
  height += offset;
  return SHeightAboveMesh(kPSR_Success, height, index);
}

EPathSearchResult CPathFindSearch::GetCeilingHeightOfRegionAtPoint(const CVector3f& point, float& lowest,
                                                                   float& highest) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f local = ToArea(*area, point);
  if (!MovesInAir()) {
    local.SetY(local.GetY() + 2.f);
  }
  TRegions regions;
  if (FindRegions(*area, regions, local, mFlags) == 0) {
    return kPSR_NoSourcePoint;
  }
  for (int i = 0; i < regions.size(); ++i) {
    const float height = regions[i]->GetHeight();
    if (i == 0) {
      highest = height;
      lowest = height;
    } else {
      lowest = rstl::min_val(height, lowest);
      highest = rstl::max_val(height, highest);
    }
  }
  return kPSR_Success;
}

EPathSearchResult CPathFindSearch::GetCeilingUpPosOfRegionAtPoint(const CVector3f& point, float& lowest,
                                                                  float& highest) const {
  CPFArea* area = Area();
  if (area == nullptr) {
    return kPSR_InvalidArea;
  }
  CVector3f local = ToArea(*area, point);
  if (!MovesInAir()) {
    local.SetY(local.GetY() + 2.f);
  }
  TRegions regions;
  if (FindRegions(*area, regions, local, mFlags) == 0) {
    return kPSR_NoSourcePoint;
  }
  highest = point.GetY();
  lowest = point.GetY();
  for (int i = 0; i < regions.size(); ++i) {
    const CVector3f ceiling = area->GetTransform() * CVector3f(local.GetX(),
                                                               regions[i]->GetCentroid().GetY() + regions[i]->GetHeight(),
                                                               local.GetZ());
    const float height = ceiling.GetY();
    if (i == 0) {
      highest = height;
      lowest = height;
    } else {
      lowest = rstl::min_val(lowest, height);
      highest = rstl::max_val(height, highest);
    }
  }
  return kPSR_Success;
}

bool CPathFindSearch::Advance() {
  if (mCurWayPoint >= 0 && mCurWayPoint < mWayPoints.size() && mAreas != nullptr) {
    const int next = mWayPoints[mCurWayPoint].GetLinkArea();
    if (next != -1) {
      if (const CPFArea* area = mAreas->AreaById(next)) {
        mArea = area->GetIndex();
      }
    }
  }
  ++mCurWayPoint;
  return mCurWayPoint < mWayPoints.size() - 1;
}

uint CPathFindSearch::GetRegionFlags() const { return mFlags; }
uint CPathFindSearch::GetCreatureMask() const { return mCreatureMask; }
uint CPathFindSearch::GetAvoidanceFilter() const { return mAvoidanceFilter; }
void CPathFindSearch::SetAvoidanceFilter(uint filter) { mAvoidanceFilter = filter; }
void CPathFindSearch::SetFlyingCreatureHeightChangeWeight(float weight) { mHeightChangeWeight = weight; }
float CPathFindSearch::GetMinimumJumpDistance2D() const { return mMinimumJumpDistance2D; }
void CPathFindSearch::SetMinimumJumpDistance2D(float distance) { mMinimumJumpDistance2D = distance; }

void CPathFindSearch::SetPositionToAvoid(const rstl::optional_object< CVector3f >& position, float distance) {
  mPositionToAvoid = SPositionToAvoid(position, distance);
}

void CPathFindSearch::ClearPositionToAvoid() {
  mPositionToAvoid = SPositionToAvoid(rstl::optional_object< CVector3f >(), 0.f);
}

bool CPathFindSearch::ShouldJumpToNextPoint(const CVector3f& pos, float lookahead) const {
  if (lookahead <= 0.f) {
    return false;
  }
  if (mCurWayPoint + 1 < mWayPoints.size() && mWayPoints[mCurWayPoint].IsJump()) {
    const CVector3f dest = GetNextJumpDestination();
    if ((dest - pos).MagSquared() < 0.25f) {
      return false;
    }
    const CVector3f start = mWayPoints[mCurWayPoint].GetPointWR();
    if (__builtin_fabsf(dest.GetY() - start.GetY()) < 1.f || __builtin_fabsf(dest.GetY() - pos.GetY()) > 0.5f) {
      return true;
    }
  }
  if (mCurWayPoint + 2 < mWayPoints.size() && mWayPoints[mCurWayPoint + 1].IsJump()) {
    const CVector3f start = mWayPoints[mCurWayPoint + 1].GetPointWR();
    const CVector3f offset = pos - start;
    if (__builtin_fabsf(pos.GetY() - start.GetY()) <= 1.f &&
        offset.GetX() * offset.GetX() + offset.GetZ() * offset.GetZ() < lookahead * lookahead) {
      if (close_enough(offset, CVector3f::skZeroVector, 0.0001f)) {
        return true;
      }
      CVector2f jump = Flat(GetNextJumpDestination() - start);
      CVector2f away = Flat(offset);
      if (jump.IsNormalizable()) {
        jump.Normalize();
      }
      if (away.IsNormalizable()) {
        away.Normalize();
      }
      if (CVector2f::Dot(jump, away) < 0.f) {
        return true;
      }
    }
  }
  return false;
}

CVector3f CPathFindSearch::GetNextJumpDestination() const {
  int start;
  if (mCurWayPoint + 1 < mWayPoints.size() && mWayPoints[mCurWayPoint].IsJump()) {
    start = mCurWayPoint;
  } else if (mCurWayPoint + 2 < mWayPoints.size() && mWayPoints[mCurWayPoint + 1].IsJump()) {
    start = mCurWayPoint + 1;
  } else {
    return CVector3f::skZeroVector;
  }
  for (int i = start + 1; i < mWayPoints.size() - 1; ++i) {
    if (!mWayPoints[i].IsJump() || mWayPoints[i].GetLink() != -1) {
      return mWayPoints[i].GetPointWR();
    }
  }
  return mWayPoints[mWayPoints.size() - 1].GetPointWR();
}

float CPathFindSearch::GetDistanceSquaredToNextJumpStart(const CVector3f& pos) const {
  if (mHasJumps) {
    for (int i = GetNextWayPoint(); i < mWayPoints.size(); ++i) {
      if (mWayPoints[i].IsJump()) {
        return (mWayPoints[i].GetPointWR() - pos).MagSquared();
      }
    }
  }
  return __FLT_MAX__;
}

bool CPathFindSearch::ExecutingJump() const {
  for (int i = mCurWayPoint - 1; i <= mCurWayPoint + 1; ++i) {
    if (i >= 0 && i + 1 < mWayPoints.size() && mWayPoints[i].IsJump()) {
      return true;
    }
  }
  return false;
}

bool CPathFindSearch::NextPointIsInAirRegionOrAboveGround(float height) const {
  if (mCurWayPoint + 1 >= mWayPoints.size()) {
    return false;
  }
  const CPathPoint& point = mWayPoints[mCurWayPoint + 1];
  if (const CPFRegion* region = point.GetRegion()) {
    if (region->GetFlags() & 2) {
      return true;
    }
  }
  float above = 0.f;
  return GetHeightOfPointAboveMesh(point.GetPointWR(), above, mObstructions, 0.f, 0, 0) == kPSR_Success &&
         above >= height;
}

bool CPathFindSearch::ShouldClearObstruction(const CVector3f& pos, float distance, TObstructions ignore) const {
  if (!mHasObstructions) {
    return false;
  }
  const rstl::optional_object< CPathPoint > point = GetNextObstructionPoint(ignore);
  if (!point.valid()) {
    return false;
  }
  const CPFRegion* region = point->GetRegion();
  return region != nullptr && region->HasAnyObstruction() && !region->HasAnyObstruction(ignore, kNoEntities) &&
         (point->GetPointWR() - pos).MagSquared() <= distance * distance;
}

rstl::optional_object< CPathPoint > CPathFindSearch::GetNextObstructionPoint(TObstructions ignore) const {
  if (mHasObstructions) {
    for (int i = GetNextWayPoint(); i < mWayPoints.size(); ++i) {
      const CPFRegion* region = mWayPoints[i].GetRegion();
      if (region != nullptr && region->HasAnyObstruction() && !region->HasAnyObstruction(ignore, kNoEntities)) {
        return mWayPoints[i];
      }
    }
  }
  return rstl::optional_object< CPathPoint >();
}

float CPathFindSearch::GetDistanceSquaredToNextStepUp(const CVector3f& pos) const {
  if (mHasStepsUp) {
    const int next = rstl::max_val(GetNextWayPoint(), 1);
    for (int i = next - 1; i < mWayPoints.size(); ++i) {
      if (mWayPoints[i].GetType() == CPathPoint::kPT_StepUp) {
        return (mWayPoints[i].GetPointWR() - pos).MagSquared();
      }
    }
  }
  return __FLT_MAX__;
}

CPFRegion* CPathFindSearch::GetNextReservedRegion(const CVector3f& pos, float distance, uint avoidance) const {
  for (int i = GetNextWayPoint(); i < mWayPoints.size(); ++i) {
    CPFRegion* region = mWayPoints[i].Region();
    if (region == nullptr) {
      continue;
    }
    if (!((mWayPoints[i].GetPointWR() - pos).MagSquared() <= distance * distance)) {
      return nullptr;
    }
    if (region->Data()->GetAvoidanceFlags() & avoidance) {
      return region;
    }
  }
  return nullptr;
}

void CPathFindSearch::ComputeFloorAndCeilingThroughLink(float ceiling, const CVector3f& floor, float& lowest,
                                                        float& highest) const {
  const float height = ceiling - floor.GetY();
  const float halfOwn = mHeight * 0.5f;
  const float half = height * 0.5f;
  if (halfOwn < half) {
    const float margin = mHeight < half ? mHeight : half + mMaxCeilingMargin;
    lowest = floor.GetY() + margin;
    highest = height + floor.GetY() - margin;
    if (mRootPosition == CPFRegion::kRP_Top) {
      lowest += halfOwn;
      highest += halfOwn;
    } else if (mRootPosition == CPFRegion::kRP_Bottom) {
      lowest -= halfOwn;
      highest -= halfOwn;
    }
  } else {
    lowest = floor.GetY() + half;
    highest = lowest;
  }
}

CPathFindSearch::SFailedSearch* CPathFindSearch::FindFailedPathSearch(int from, int to) {
  for (TFailedSearches::iterator it = mFailedSearches.begin(); it != mFailedSearches.end(); ++it) {
    if (it->mFrom == from && it->mTo == to && it->mFlags == mFlags) {
      return it;
    }
  }
  return mFailedSearches.end();
}

void CPathFindSearch::ClearOldPriorFailedSearches(const CPFArea& area) {
  for (TFailedSearches::iterator it = mFailedSearches.begin(); it != mFailedSearches.end();) {
    if (area.GetTick() - it->mTick >= 31) {
      it = mFailedSearches.erase(it, it + 1);
    } else {
      ++it;
    }
  }
}
