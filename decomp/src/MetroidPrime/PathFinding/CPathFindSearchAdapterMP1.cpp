#include "MetroidPrime/PathFinding/CPathFindSearchAdapterMP1.hpp"

#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"

CPathFindSearchAdapterMP1::CPathFindSearchAdapterMP1(CPFAreaMP1* area, uint flags, int index, float radius, float height)
: CPathFindSearchMP1(area, flags, index, radius, height), mImplementation(kSI_MP1) {}

CPathFindSearchAdapterMP1::~CPathFindSearchAdapterMP1() {}

void CPathFindSearchAdapterMP1::UsePathFindSearchImplementation(ESearchImplementation implementation) {
  mImplementation = implementation;
}

CPathFindSearchMP1::EResult CPathFindSearchAdapterMP1::Search(const CVector3f& source, const CVector3f& destination) {
  switch (mImplementation) {
  case kSI_MP1:
    return CPathFindSearchMP1::Search(source, destination);
  case kSI_Modern: {
    const EResult result =
        EResult(mSearch->Search(source, destination, rstl::optional_object< CVector3f >(), nullptr));
    mWaypoints.clear();
    mCurWaypoint = 0;
    mResult = result;
    const rstl::reserved_vector< CPathPoint, 32 >& points = mSearch->GetWayPoints();
    for (int i = 0; i < 16 && i < points.size(); ++i) {
      mWaypoints.push_back(points[i].GetPointWR());
    }
    return result;
  }
  }
  return kR_InvalidArea;
}

CPathFindSearchMP1::EResult CPathFindSearchAdapterMP1::FindClosestReachablePoint(const CVector3f& source,
                                                                                 CVector3f& destination) const {
  switch (mImplementation) {
  case kSI_MP1:
    return CPathFindSearchMP1::FindClosestReachablePoint(source, destination);
  case kSI_Modern:
    return EResult(mSearch->FindClosestReachablePoint(source, destination));
  }
  return kR_InvalidArea;
}

CPathFindSearchMP1::EResult CPathFindSearchAdapterMP1::PathExists(const CVector3f& source,
                                                                  const CVector3f& destination) const {
  switch (mImplementation) {
  case kSI_MP1:
    return CPathFindSearchMP1::PathExists(source, destination);
  case kSI_Modern:
    return EResult(mSearch->PathExists(source, destination));
  }
  return kR_InvalidArea;
}

CPathFindSearchMP1::EResult CPathFindSearchAdapterMP1::OnPath(const CVector3f& pos) const {
  switch (mImplementation) {
  case kSI_MP1:
    return CPathFindSearchMP1::OnPath(pos);
  case kSI_Modern:
    return EResult(mSearch->OnPath(pos));
  }
  return kR_InvalidArea;
}

const rstl::reserved_vector< CVector3f, 16 >& CPathFindSearchAdapterMP1::GetPath() const { return mWaypoints; }

void CPathFindSearchAdapterMP1::SetRadius(float radius) {
  if (mSearch) {
    mSearch->SetRadius(radius);
  }
  mRadius = radius;
}

void CPathFindSearchAdapterMP1::SetHeight(float height) {
  if (mSearch) {
    mSearch->SetHeight(height);
  }
  mHeight = height;
}

void CPathFindSearchAdapterMP1::SetMaxSearchRadiusOutsideRegion(float radius) {
  if (mSearch) {
    mSearch->SetMaxSearchRadiusOutsideRegion(radius);
  }
  mPadding = radius;
}

void CPathFindSearchAdapterMP1::SetFlags(uint flags) {
  if (mSearch) {
    mSearch->SetFlags(TranslateMP1CreatureFlags(flags));
  }
  mFlags = flags;
}

uint CPathFindSearchAdapterMP1::TranslateMP1CreatureFlags(uint flags) { return flags; }

float CPathFindSearchAdapterMP1::GetRadius() const { return mRadius; }

float CPathFindSearchAdapterMP1::GetHeight() const { return mHeight; }

void CPathFindSearchAdapterMP1::SetAllowOffMeshPathEndpointsForFliers(bool allow) { mAllowOffMeshEndpoints = allow; }
