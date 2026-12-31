#include "MetroidPrime/PathFinding/CPathFindPointSearch.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/NPathFindPoint.hpp"
#include "rstl/reserve_more.hpp"

#include <float.h>

using NPathFindPoint::CPFPoint;
using NPathFindPoint::CPFPointSearchList;
using NPathFindPoint::CPFPointSearchNode;

CPathFindPointSearchFilter::CPathFindPointSearchFilter(float radius, uint flags, TPathPointFlags kinds, int connectedTo)
: mDirection(CVector3f::skZeroVector)
, mMinCosine(-1.f)
, mRadius(radius)
, mFlags(flags)
, mConnectedTo(connectedTo)
, mKinds(kinds) {}

CPathFindPointSearchFilter::CPathFindPointSearchFilter(CVector3f direction, CRelAngle angle, float radius, uint flags,
                                                       TPathPointFlags kinds, int connectedTo)
: mDirection(direction)
, mMinCosine(CMath::FastCosR(angle.AsRadians()))
, mRadius(radius)
, mFlags(flags)
, mConnectedTo(connectedTo)
, mKinds(kinds) {}

CPathFindPointSearch::CPathFindPointSearch(CPFAreaManager& areas) : mAreas(&areas), mArea(-1) {}

CPathFindPointSearch::~CPathFindPointSearch() {}

CVector3f CPathFindPointSearch::GetSplinePoint(int index, float t) const {
  const int count = mWayPoints.size();
  if (count == 0) {
    return CVector3f::skZeroVector;
  }
  if (index < 0) {
    return mWayPoints[0];
  }
  if (index >= count - 1) {
    return mWayPoints[count - 1];
  }
  return CMath::GetCatmullRomSplinePoint(mWayPoints[index > 0 ? index - 1 : 0], mWayPoints[index],
                                         mWayPoints[index + 1], mWayPoints[index < count - 2 ? index + 2 : count - 1],
                                         t);
}

CPathFindPointSearch::EResult
CPathFindPointSearch::FindClosestPhysicalPoint(const CVector3f& pos, int& point,
                                               const CPathFindPointSearchFilter& filter) const {
  const CPFArea* const area = mAreas->AreaById(mArea);
  if (area == nullptr) {
    return kR_NotConnected;
  }
  const CVector3f direction = CVector3f(filter.mDirection).AsNormalizedOrZero();
  const bool anyDirection =
      close_enough(direction, CVector3f::skZeroVector, 0.0001f) || close_enough(filter.mMinCosine, -1.f);
  float closestSq = FLT_MAX;
  bool found = false;
  for (int i = 0; i < area->GetNumPoints(); ++i) {
    const CPFPoint& candidate = area->GetPoint(i);
    if (!filter.mKinds.Has(candidate.IsSpecial() ? CPathFindPointSearchFilter::kPPF_Special
                                                 : CPathFindPointSearchFilter::kPPF_Plain) ||
        (filter.mFlags != 0 && (candidate.GetFlags() & filter.mFlags) == 0) ||
        (filter.mConnectedTo != -1 && !area->PointPathExists(i, filter.mConnectedTo))) {
      continue;
    }
    const CVector3f delta = candidate.GetPos() - pos;
    const float distanceSq = delta.MagSquared();
    if (distanceSq >= closestSq ||
        (!anyDirection && CVector3f::Dot(delta.AsNormalizedOrZero(), direction) < filter.mMinCosine)) {
      continue;
    }
    closestSq = distanceSq;
    found = true;
    point = i;
  }
  if (!found) {
    return kR_NotConnected;
  }
  return closestSq < filter.mRadius * filter.mRadius ? kR_Success : kR_NoPath;
}

CPathFindPointSearch::EResult
CPathFindPointSearch::FindAllFilteredPathPoints(const CVector3f& pos, const CPathFindPointSearchFilter& filter,
                                                rstl::vector< int >& points) const {
  const CPFArea* const area = mAreas->AreaById(mArea);
  if (area == nullptr) {
    return kR_NotConnected;
  }
  points.clear();
  const float radiusSq = filter.mRadius * filter.mRadius;
  const CVector3f direction = CVector3f(filter.mDirection).AsNormalizedOrZero();
  const bool anyDirection =
      close_enough(direction, CVector3f::skZeroVector, 0.0001f) || close_enough(filter.mMinCosine, -1.f);
  for (int i = 0; i < area->GetNumPoints(); ++i) {
    const CPFPoint& candidate = area->GetPoint(i);
    if (!filter.mKinds.Has(candidate.IsSpecial() ? CPathFindPointSearchFilter::kPPF_Special
                                                 : CPathFindPointSearchFilter::kPPF_Plain) ||
        (filter.mFlags != 0 && (candidate.GetFlags() & filter.mFlags) == 0) ||
        (filter.mConnectedTo != -1 && !area->PointPathExists(i, filter.mConnectedTo))) {
      continue;
    }
    const CVector3f delta = candidate.GetPos() - pos;
    if (delta.MagSquared() >= radiusSq ||
        (!anyDirection && CVector3f::Dot(delta.AsNormalizedOrZero(), direction) < filter.mMinCosine)) {
      continue;
    }
    rstl::reserve_more(points, 1);
    points.push_back(i);
  }
  return points.size() > 0 ? kR_Success : kR_NoPath;
}

CPathFindPointSearch::EResult CPathFindPointSearch::Search(const CPFPoint& source, const CPFPoint& destination) {
  mWayPoints.clear();
  const CPFArea* const area = mAreas->AreaById(mArea);
  if (area != nullptr && area->PointPathExists(&source, &destination)) {
    return AStarSearch(destination, source); // so that the way points come in order
  }
  return kR_NotConnected;
}

CPathFindPointSearch::EResult CPathFindPointSearch::AStarSearch(const CPFPoint& source, const CPFPoint& destination) {
  const CPFArea* const area = mAreas->AreaById(mArea);
  if (area == nullptr) {
    return kR_NoPath;
  }
  CPFPointSearchList* const list = mAreas->AreaById(mArea)->PointSearchList();
  if (list == nullptr) {
    return kR_NoPath;
  }
  list->Clear();
  const int sourceIndex = area->GetPointIndex(source);
  const int goal = area->GetPointIndex(destination);
  const CVector3f& goalPos = area->GetPoint(goal).GetPos();

  CPFPointSearchNode* const first = list->SearchNode(sourceIndex);
  first->mIndex = sourceIndex;
  first->mCost = 0.f;
  first->mParent = nullptr;
  first->mHeuristic = FastSqrtF((goalPos - mAreas->AreaById(mArea)->GetPoint(sourceIndex).GetPos()).MagSquared());
  first->mDiscovered = true;
  first->mClosed = false;
  list->Push(first);

  while (!list->IsEmpty()) {
    CPFPointSearchNode* const node = list->Pop();
    if (node->mIndex == goal) {
      for (const CPFPointSearchNode* at = node; at != nullptr && mWayPoints.size() < 32; at = at->mParent) {
        mWayPoints.push_back(area->GetPoint(at->mIndex).GetPos());
      }
      return kR_Success;
    }
    const CPFPoint& point = area->GetPoint(node->mIndex);
    for (int i = 0; i < point.GetNumLinks(); ++i) {
      const int index = point.GetLink(i);
      if (node->mParent != nullptr && node->mParent->mIndex == index) {
        continue;
      }
      const float cost = node->mCost + point.GetLinkCost(i);
      const CVector3f& pos = mAreas->AreaById(mArea)->GetPoint(index).GetPos();
      const float heuristicSq = (goalPos - pos).MagSquared();
      CPFPointSearchNode* const next = list->SearchNode(index);
      if ((next->mDiscovered && cost > next->mCost) || (next->mClosed && cost > next->mCost)) {
        continue;
      }
      next->mParent = node;
      next->mIndex = index;
      next->mClosed = false;
      next->mCost = cost;
      next->mHeuristic = FastSqrtF(heuristicSq);
      if (next->mDiscovered) {
        list->Update(next);
      } else {
        list->Push(next);
        next->mDiscovered = true;
      }
    }
    node->mClosed = true;
  }
  return kR_NoPath;
}
