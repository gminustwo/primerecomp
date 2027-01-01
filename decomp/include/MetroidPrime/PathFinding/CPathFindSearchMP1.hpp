#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CPFAreaMP1;
class CPFRegionMP1;

// Finds a way through a room's walkable regions and leads along it.
class CPathFindSearchMP1 {
public:
  // The values' names are the GameCube game's.
  enum EResult { kR_None = -1, kR_Success, kR_InvalidArea, kR_NoSourcePoint, kR_NoDestPoint, kR_NoPath };

  CPathFindSearchMP1(CPFAreaMP1* area, uint flags, int index, float radius, float height);

  EResult Search(const CVector3f& source, const CVector3f& destination);
  EResult FindClosestReachablePoint(const CVector3f& source, CVector3f& destination) const;
  EResult PathExists(const CVector3f& source, const CVector3f& destination) const;
  EResult OnPath(const CVector3f& pos) const;
  bool SegmentOver(const CVector3f& pos) const;
  // These leave the point as it is where there is no path.
  void GetSplineTangent(CVector3f& tangent, const CVector3f& pos) const;
  void GetSplinePoint(CVector3f& point, const CVector3f& pos) const;
  void GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, float lookahead) const;
  void GetPathHeading(CVector3f& heading, const CVector3f& pos) const;
  float DistanceToGoal(const CVector3f& pos) const;

  // The names are the GameCube game's.
  inline const rstl::reserved_vector< CVector3f, 16 >& GetWaypoints() const { return mWaypoints; }
  inline const CVector3f& GetPoint() const {
    return mCurWaypoint + 1 < mWaypoints.size() ? mWaypoints[mCurWaypoint + 1]
                                                : mWaypoints[mCurWaypoint];
  }
  inline EResult GetResult() const { return mResult; }
  inline bool IsShagged() const { return mResult != kR_Success; }
  inline void Advance() { ++mCurWaypoint; }
  inline int GetCurrentWaypoint() const { return mCurWaypoint; }
  inline bool IsOver() const { return mCurWaypoint >= mWaypoints.size() - 1; }
  inline CPFAreaMP1* GetArea() const { return mArea; }
  inline void SetArea(CPFAreaMP1* area) { mArea = area; }

protected:
  bool Search(rstl::reserved_vector< CPFRegionMP1*, 4 >& sourceRegions, const CVector3f& source,
              rstl::reserved_vector< CPFRegionMP1*, 4 >& destRegions,
              const CVector3f& destination) const;
  void GetSplinePoint(CVector3f& point, const CVector3f& pos, int waypoint) const;
  void GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, int waypoint,
                                   float lookahead) const;

  CPFAreaMP1* mArea;
  rstl::reserved_vector< CVector3f, 16 > mWaypoints;
  int mCurWaypoint;
  EResult mResult;
  float mHeight;
  float mRadius;
  float mPadding;
  uint mFlags; // 2: flyer, 4: a path always exists (swimmers)
  uint mIndexMask;
  bool mAllowOffMeshEndpoints; // for flyers

  friend struct SPathFindSearchMP1Layout;
};
CHECK_SIZEOF(CPathFindSearchMP1, 0xf0);

struct SPathFindSearchMP1Layout {
  CHECK_OFFSETOF(CPathFindSearchMP1, mWaypoints, 0x8);
  CHECK_OFFSETOF(CPathFindSearchMP1, mCurWaypoint, 0xcc);
  CHECK_OFFSETOF(CPathFindSearchMP1, mAllowOffMeshEndpoints, 0xe8);
};
