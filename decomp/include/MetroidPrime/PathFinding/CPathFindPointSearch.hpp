#pragma once

#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CPFAreaManager;
namespace NPathFindPoint {
class CPFPoint;
}

// Which points to look for. The fields' names are guesses.
class CPathFindPointSearchFilter {
public:
  enum EPathPointFlags { kPPF_Plain, kPPF_Special, kPPF_Max }; // the names are guesses: points without and with x30_
  typedef rstl::enum_bit_field< EPathPointFlags, ushort, kPPF_Max > TPathPointFlags;

  CPathFindPointSearchFilter(float radius, uint flags, TPathPointFlags kinds, int connectedTo);
  // Only what lies within the angle of the direction.
  CPathFindPointSearchFilter(CVector3f direction, CRelAngle angle, float radius, uint flags, TPathPointFlags kinds,
                             int connectedTo);

private:
  CVector3f mDirection;
  float mMinCosine;
  float mRadius;
  uint mFlags;      // one of these, 0 for any
  int mConnectedTo; // a point, or -1
  TPathPointFlags mKinds;

  friend class CPathFindPointSearch;
};
CHECK_SIZEOF(CPathFindPointSearchFilter, 0x20);

// Finds ways along an area's points.
class CPathFindPointSearch {
public:
  enum EResult { kR_Success, kR_NoPath, kR_NotConnected }; // the names are guesses

  explicit CPathFindPointSearch(CPFAreaManager& areas);
  ~CPathFindPointSearch();

  EResult Search(const NPathFindPoint::CPFPoint& source, const NPathFindPoint::CPFPoint& destination);
  // kR_NoPath when the closest one is outside the radius, kR_NotConnected when there is none.
  EResult FindClosestPhysicalPoint(const CVector3f& pos, int& point, const CPathFindPointSearchFilter& filter) const;
  EResult FindAllFilteredPathPoints(const CVector3f& pos, const CPathFindPointSearchFilter& filter,
                                    rstl::vector< int >& points) const;
  CVector3f GetSplinePoint(int index, float t) const; // between the way points at the index and the next
  // The game inlines these; the names are guesses.
  inline void SetArea(int area) { mArea = area; }
  inline int GetAreaIndex() const { return mArea; }
  inline CPFAreaManager& Areas() const { return *mAreas; }
  inline const rstl::reserved_vector< CVector3f, 32 >& GetWayPoints() const { return mWayPoints; }
  inline void ClearWayPoints() { mWayPoints.clear(); }

private:
  EResult AStarSearch(const NPathFindPoint::CPFPoint& source, const NPathFindPoint::CPFPoint& destination);

  CPFAreaManager* mAreas;
  int mArea;
  rstl::reserved_vector< CVector3f, 32 > mWayPoints;
};
CHECK_SIZEOF(CPathFindPointSearch, 0x190);
