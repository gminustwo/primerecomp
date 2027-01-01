#include "MetroidPrime/PathFinding/CPathFindSearchMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/PathFinding/CPFAreaMP1.hpp"

// A point of the room in the area's own space, a little above the ground for those that walk.
static inline CVector3f ToArea(const CPFAreaMP1& area, const CVector3f& point) {
  return area.GetTransform().TransposeRotate(point - area.GetTransform().GetTranslation());
}

CPFOpenListMP1::CPFOpenListMP1() {
  mRegion.SetData(&mRegionData);
  Clear();
}

void CPFOpenListMP1::Clear() {
  mRegion.Data()->SetOpenMore(&mRegion);
  mRegion.Data()->SetOpenLess(&mRegion);
  mBitSet.Clear();
}

void CPFOpenListMP1::Push(CPFRegionMP1* region) {
  mBitSet.Add(region->GetIndex());
  CPFRegionMP1* more = mRegion.Data()->GetOpenMore();
  while (more != &mRegion && region->Data()->GetCost() > more->Data()->GetCost()) {
    more = more->Data()->GetOpenMore();
  }
  more->Data()->GetOpenLess()->Data()->SetOpenMore(region);
  region->Data()->SetOpenLess(more->Data()->GetOpenLess());
  more->Data()->SetOpenLess(region);
  region->Data()->SetOpenMore(more);
}

CPFRegionMP1* CPFOpenListMP1::Pop() {
  CPFRegionMP1* region = mRegion.Data()->GetOpenMore();
  if (region == &mRegion) {
    return nullptr;
  }
  Pop(region);
  return region;
}

void CPFOpenListMP1::Pop(CPFRegionMP1* region) {
  mBitSet.Rmv(region->GetIndex());
  region->Data()->GetOpenMore()->Data()->SetOpenLess(region->Data()->GetOpenLess());
  region->Data()->GetOpenLess()->Data()->SetOpenMore(region->Data()->GetOpenMore());
  region->Data()->SetOpenMore(nullptr);
  region->Data()->SetOpenLess(nullptr);
}

bool CPFOpenListMP1::Test(CPFRegionMP1* region) { return mBitSet.Test(region->GetIndex()); }

CPathFindSearchMP1::CPathFindSearchMP1(CPFAreaMP1* area, uint flags, int index, float radius, float height)
: mArea(area)
, mCurWaypoint(0)
, mResult(kR_None)
, mHeight(height)
, mRadius(radius)
, mPadding(10.f)
, mFlags(flags)
, mIndexMask(1 << index)
, mAllowOffMeshEndpoints(true) {}

CPathFindSearchMP1::EResult CPathFindSearchMP1::Search(const CVector3f& source, const CVector3f& destination) {
  mWaypoints.clear();
  mCurWaypoint = 0;
  if (!mArea || mArea->GetNumRegions() > 512) {
    return mResult = kR_InvalidArea;
  }
  if (close_enough(source, destination, 0.0001f)) {
    mWaypoints.push_back(source);
    return mResult = kR_Success;
  }

  CVector3f localSource = ToArea(*mArea, source);
  CVector3f localDest = ToArea(*mArea, destination);
  if (!(mFlags & 2) && !(mFlags & 4)) {
    localSource[1] += 0.3f;
    localDest[1] += 0.3f;
  }

  bool outsideSource = false;
  bool outsideDest = false;
  rstl::reserved_vector< CVector3f, 16 > points;
  rstl::reserved_vector< CPFRegionMP1*, 4 > sourceRegions;
  if (mArea->FindRegions(sourceRegions, localSource, mFlags, mIndexMask) == 0) {
    CPFRegionMP1* region = mArea->FindClosestRegion(localSource, mFlags, mIndexMask, mPadding);
    if (!region) {
      return mResult = kR_NoSourcePoint;
    }
    if (mFlags & 2 || mFlags & 4) {
      outsideSource = true;
      points.push_back(localSource);
    }
    sourceRegions.push_back(region);
    localSource = mArea->GetClosestPoint();
  }

  const CVector3f finalDest = localDest;
  rstl::reserved_vector< CPFRegionMP1*, 4 > destRegions;
  if (mArea->FindRegions(destRegions, localDest, mFlags, mIndexMask) == 0) {
    CPFRegionMP1* region = mArea->FindClosestRegion(localDest, mFlags, mIndexMask, mPadding);
    if (!region) {
      return mResult = kR_NoDestPoint;
    }
    if (mAllowOffMeshEndpoints && (mFlags & 2 || mFlags & 4)) {
      outsideDest = true;
    }
    destRegions.push_back(region);
    localDest = mArea->GetClosestPoint();
  }

  rstl::reserved_vector< CPFRegionMP1*, 4 > uniqueSources;
  rstl::reserved_vector< CPFRegionMP1*, 4 > uniqueDests;
  bool noPath = true;
  for (int i = 0; i < sourceRegions.size(); ++i) {
    for (int j = 0; j < destRegions.size(); ++j) {
      if (sourceRegions[i] == destRegions[j]) {
        if (!(mFlags & 2) && !(mFlags & 4)) {
          destRegions[j]->DropToGround(localSource);
          destRegions[j]->DropToGround(localDest);
        }
        const CTransform4f& transform = mArea->GetTransform();
        mWaypoints.push_back(transform * localSource);
        if (!close_enough(localSource, localDest, 0.0001f)) {
          mWaypoints.push_back(transform * localDest);
        }
        if (outsideDest && !close_enough(localDest, finalDest, 0.0001f)) {
          mWaypoints.push_back(transform * finalDest);
        }
        return mResult = kR_Success;
      }
      if (mArea->PathExists(sourceRegions[i], destRegions[j], mFlags)) {
        int sourceIdx = uniqueSources.size();
        while (--sourceIdx >= 0) {
          if (uniqueSources[sourceIdx] == sourceRegions[i]) {
            break;
          }
        }
        if (sourceIdx < 0) {
          uniqueSources.push_back(sourceRegions[i]);
        }
        int destIdx = uniqueDests.size();
        while (--destIdx >= 0) {
          if (uniqueDests[destIdx] == destRegions[j]) {
            break;
          }
        }
        if (destIdx < 0) {
          uniqueDests.push_back(destRegions[j]);
        }
        noPath = false;
      }
    }
  }

  if (noPath || !Search(uniqueSources, localSource, uniqueDests, localDest)) {
    return mResult = kR_NoPath;
  }

  CPFRegionMP1* destRegion = uniqueDests[0];
  CPFRegionMP1* sourceRegion = uniqueSources[0];
  CPFRegionMP1* region = destRegion;
  int numLinks = 0;
  do {
    CPFRegionMP1* parent = region->Data()->GetParent();
    parent->SetLinkTo(region->GetIndex());
    region = parent;
    ++numLinks;
  } while (region != sourceRegion);

  bool includeDest = true;
  const int firstPoint = (outsideSource ? 1 : 0) + 1;
  int lastPoint = numLinks - 1 + firstPoint;
  if (lastPoint >= points.capacity()) {
    lastPoint = points.capacity() - 1;
  }
  if (lastPoint + (outsideDest ? 1 : 0) + 1 >= points.capacity()) {
    includeDest = false;
  }
  if (!(mFlags & 2) && !(mFlags & 4)) {
    sourceRegion->DropToGround(localSource);
    destRegion->DropToGround(localDest);
  }

  const float halfHeight = 0.5f * mHeight;
  points.push_back(localSource);
  region = sourceRegion;
  for (int j = firstPoint; j <= lastPoint; ++j) {
    const CPFLinkMP1* link = region->GetPathLink();
    CPFRegionMP1* linkRegion = &mArea->GetRegion(link->GetRegion());
    CVector3f midpoint = region->GetLinkMidPoint(*link);
    if (mFlags & 2 || mFlags & 4) {
      const float height = CMath::FastMin(region->GetHeight(), linkRegion->GetHeight());
      const float lower = halfHeight + midpoint.GetY();
      const float upper = height + midpoint.GetY() - halfHeight;
      midpoint[1] = CMath::Clamp(lower, destination.GetY(), upper);
    }
    points.push_back(midpoint);
    region = linkRegion;
  }
  if (includeDest) {
    points.push_back(localDest);
    if (outsideDest) {
      points.push_back(finalDest);
    }
  }

  for (int i = 0; i < 2; ++i) {
    region = sourceRegion;
    for (int j = firstPoint; j <= (includeDest ? lastPoint : lastPoint - 1); ++j) {
      const CPFLinkMP1* link = region->GetPathLink();
      CPFRegionMP1* linkRegion = &mArea->GetRegion(link->GetRegion());
      if (mFlags & 2 || mFlags & 4) {
        const float height = CMath::FastMin(region->GetHeight(), linkRegion->GetHeight());
        points[j] = region->FitThroughLink3d(points[j - 1], *link, height, points[j + 1], mRadius, halfHeight);
      } else {
        points[j] = region->FitThroughLink2d(points[j - 1], *link, points[j + 1], mRadius);
      }
      region = linkRegion;
    }
  }

  const CTransform4f& transform = mArea->GetTransform();
  for (int i = 0; i < points.size(); ++i) {
    if (i == points.size() - 1 || !close_enough(points[i], points[i + 1], 0.0001f)) {
      mWaypoints.push_back(transform * points[i]);
    }
  }
  return mResult = kR_Success;
}

bool CPathFindSearchMP1::Search(rstl::reserved_vector< CPFRegionMP1*, 4 >& sourceRegions,
                                const CVector3f& source,
                                rstl::reserved_vector< CPFRegionMP1*, 4 >& destRegions,
                                const CVector3f& destination) const {
  CPFBitSetMP1& closedSet = mArea->ClosedSet();
  CPFOpenListMP1& openList = mArea->OpenList();
  closedSet.Clear();
  openList.Clear();

  rstl::reserved_vector< CVector3f, 4 > destCentroids;
  for (int i = 0; i < destRegions.size(); ++i) {
    destCentroids.push_back(destRegions[i]->GetCentroid());
    destRegions[i]->SetCentroid(destination);
  }
  rstl::reserved_vector< CVector3f, 4 > sourceCentroids;
  const float h = (destination - source).Magnitude();
  for (int i = 0; i < sourceRegions.size(); ++i) {
    CPFRegionMP1* region = sourceRegions[i];
    sourceCentroids.push_back(region->GetCentroid());
    region->SetCentroid(source);
    region->Data()->Setup(nullptr, 0.f, h);
    openList.Push(region);
  }

  CPFRegionMP1* region;
  while ((region = openList.Pop()) != nullptr) {
    for (int i = 0; i < destRegions.size(); ++i) {
      if (destRegions[i] == region) {
        goto found;
      }
    }
    closedSet.Add(region->GetIndex());
    for (int i = 0; i < region->GetNumLinks(); ++i) {
      CPFRegionMP1* linkRegion = &mArea->GetRegion(region->GetLink(i)->GetRegion());
      if (linkRegion != region->Data()->GetParent() && (linkRegion->GetFlags() & 0xff & mFlags) &&
          ((linkRegion->GetFlags() >> 16) & 0xff & mIndexMask)) {
        const float distance = FastSqrtF((linkRegion->GetCentroid() - region->GetCentroid()).MagSquared());
        const float g = region->Data()->GetG() + distance;
        if ((!closedSet.Test(linkRegion->GetIndex()) && !openList.Test(linkRegion)) ||
            !(linkRegion->Data()->GetG() <= g)) {
          if (openList.Test(linkRegion)) {
            openList.Pop(linkRegion);
            linkRegion->Data()->Setup(region, g);
          } else {
            closedSet.Rmv(linkRegion->GetIndex());
            const float nextH = FastSqrtF((destination - linkRegion->GetCentroid()).MagSquared());
            linkRegion->Data()->Setup(region, g, nextH);
          }
          openList.Push(linkRegion);
        }
      }
    }
  }

found:
  for (int i = 0; i < sourceRegions.size(); ++i) {
    sourceRegions[i]->SetCentroid(sourceCentroids[i]);
  }
  for (int i = 0; i < destRegions.size(); ++i) {
    destRegions[i]->SetCentroid(destCentroids[i]);
  }
  if (region) {
    destRegions.clear();
    destRegions.push_back(region);
    while (region->Data()->GetParent()) {
      region = region->Data()->GetParent();
    }
    sourceRegions.clear();
    sourceRegions.push_back(region);
  }
  return region != nullptr;
}

CPathFindSearchMP1::EResult CPathFindSearchMP1::FindClosestReachablePoint(const CVector3f& source,
                                                                          CVector3f& destination) const {
  if (!mArea) {
    return kR_InvalidArea;
  }
  CVector3f localSource = ToArea(*mArea, source);
  CVector3f localDest = ToArea(*mArea, destination);
  if (!(mFlags & 2) && !(mFlags & 4)) {
    localSource[1] += 0.3f;
    localDest[1] += 0.3f;
  }

  rstl::reserved_vector< CPFRegionMP1*, 4 > regions;
  if (mArea->FindRegions(regions, localSource, mFlags, mIndexMask) == 0) {
    CPFRegionMP1* region = mArea->FindClosestRegion(localSource, mFlags, mIndexMask, mPadding);
    if (!region) {
      return kR_NoSourcePoint;
    }
    regions.push_back(region);
  }

  CVector3f closestPoint = mArea->FindClosestReachablePoint(regions, localDest, mFlags, mIndexMask);
  closestPoint[1] += 0.3f;
  destination = mArea->GetTransform() * closestPoint;
  return kR_Success;
}

CPathFindSearchMP1::EResult CPathFindSearchMP1::PathExists(const CVector3f& source,
                                                           const CVector3f& destination) const {
  if (!mArea) {
    return kR_InvalidArea;
  }
  CVector3f localSource = ToArea(*mArea, source);
  CVector3f localDest = ToArea(*mArea, destination);
  if (!(mFlags & 2) && !(mFlags & 4)) {
    localSource[1] += 0.3f;
    localDest[1] += 0.3f;
  }

  rstl::reserved_vector< CPFRegionMP1*, 4 > sourceRegions;
  if (mArea->FindRegions(sourceRegions, localSource, mFlags, mIndexMask) == 0) {
    return kR_NoSourcePoint;
  }
  rstl::reserved_vector< CPFRegionMP1*, 4 > destRegions;
  if (mArea->FindRegions(destRegions, localDest, mFlags, mIndexMask) == 0) {
    return kR_NoDestPoint;
  }
  for (int i = 0; i < sourceRegions.size(); ++i) {
    for (int j = 0; j < destRegions.size(); ++j) {
      if (sourceRegions[i] == destRegions[j] ||
          mArea->PathExists(sourceRegions[i], destRegions[j], mFlags)) {
        return kR_Success;
      }
    }
  }
  return kR_NoPath;
}

CPathFindSearchMP1::EResult CPathFindSearchMP1::OnPath(const CVector3f& pos) const {
  if (!mArea) {
    return kR_InvalidArea;
  }
  CVector3f localPoint = ToArea(*mArea, pos);
  if (!(mFlags & 2) && !(mFlags & 4)) {
    localPoint[1] += 0.3f;
  }
  rstl::reserved_vector< CPFRegionMP1*, 4 > regions;
  return mArea->FindRegions(regions, localPoint, mFlags, mIndexMask) == 0 ? kR_NoSourcePoint : kR_Success;
}
