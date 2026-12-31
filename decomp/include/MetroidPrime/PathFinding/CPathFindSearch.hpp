#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/CPFArea.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPathPoint.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CStateManager;
class CEntityGOC;
class CPathFindGOC;
class CGameArea;
class CPFAreaManager;
class CUnitVector3f;

// How the regions found become a way: straight from corner to corner, or through the middle of the links.
enum EPathFindBuilderType { kPFB_Unknown0, kPFB_LinkMidPoints }; // the names are guesses

enum EPathSearchResult { // the values' names are Prime 3's
  kPSR_None = -1,
  kPSR_Success,
  kPSR_InvalidArea,
  kPSR_NoSourcePoint,
  kPSR_NoDestPoint,
  kPSR_NoPath
};

namespace NPathFindUtils {
bool IsPointInsideLineSegment(const CVector2f& point, const CVector2f& start, const CVector2f& end);
SNavMeshRayCastResult BuildNavMeshRayCastResult(const CVector3f& from, const CVector3f& to, const CPFRegion& region,
                                                const CPFArea& area, float length);
} // namespace NPathFindUtils

// Finds ways through the rooms: Remastered's own, instead of a CPathFindSearchMP1.
class CPathFindSearch {
public:
  typedef rstl::enum_bit_field< EPathFindObstructions, uchar, kPFO_Max > TObstructions;
  typedef EPathSearchResult EResult;
  typedef SNavMeshRayCastResult SRayCastResult;
  typedef CPFArea::TRegions TRegions;
  typedef rstl::reserved_vector< CPathPoint, 32 > TPoints; // the names are guesses
  typedef rstl::reserved_vector< CPathEdge, 32 > TEdges;
  typedef TFunctorR< void, const EPathSearchResult > TResultCallback;
  typedef TFunctorR< void, void* const > TAdjustPathHeights;
  enum AreaSearchMode { kAS_Unknown0, kAS_Closest }; // with 1, one near the point will do; the names are guesses

  // The names are guesses.
  struct SHeightAboveMesh {
    inline SHeightAboveMesh(EPathSearchResult result, float height, int region)
    : mResult(result), mHeight(height), mRegion(region) {}
    inline operator EPathSearchResult() const { return mResult; }

    EPathSearchResult mResult; // anything but success when there is no mesh below or above the point
    float mHeight;
    int mRegion;
  };

  CPathFindSearch(CPFAreaManager& areas, TUniqueId owner, uint flags, TObstructions a,
                  TObstructions b, float radius, float c, float height, float d, float e, float f,
                  float g, float h, float i, float j, float k, float l, uint m,
                  EPathFindBuilderType builder, uint n, CPFRegion::ERootPosition root, float o,
                  CPFArea::ENearGroundCheckFilter filter, float p);
  CPathFindSearch(const CPathFindSearch& other); // without the way
  ~CPathFindSearch();
  CPathFindSearch& operator=(const CPathFindSearch& other);

  void DefaultAdjustPathHeights(void* data);
  void ResetPath();
  void SetArea(int area);
  CPFArea* Area() const;
  const CPFArea* GetArea() const;
  void OnPathFindAreaUnload(const CPFArea& area);
  void NotifySearchResult(EPathSearchResult result) const;
  void ConnectPathSearchResult(const TResultCallback& callback);
  void NotifyTargetAreaNotValid() const;

  EResult Search(const CVector3f& from, const CVector3f& to, const rstl::optional_object< CVector3f >& direction,
                 void* data);
  EResult FindClosestReachableRegionCentroid(const CVector3f& from, CVector3f& point, float maxDistance) const;
  EResult FindClosestReachablePoint(const CVector3f& from, CVector3f& point) const;
  EResult PathExists(const CVector3f& from, const CVector3f& to) const;
  EResult PathExists(const CVector3f& from, const CVector3f& to, uint flags) const;
  EResult OnPath(const CVector3f& point) const;
  EResult OnPath(const CVector3f& point, uint flags, TObstructions obstructions,
                 const SPathFindObstructionEntityIdSet& entities, CPFArea::ENearGroundCheckFilter filter) const;
  EResult NearlyOnPath(const CVector3f& point, float maxDistance) const;
  CPFArea* CPFAreaFromPointWR(const CVector3f& point, AreaSearchMode mode) const;

  // Without flags or creature mask, its own.
  SHeightAboveMesh GetHeightOfPointAboveMesh(const CVector3f& point, float& height, float maxDistance, uint flags,
                                             uint creatureMask) const;
  SHeightAboveMesh GetHeightOfPointAboveMesh(const CVector3f& point, float& height, TObstructions obstructions,
                                             float maxDistance, uint flags, uint creatureMask) const;
  SHeightAboveMesh GetHeightOfPointAboveMesh(CPFArea& area, const CVector3f& point, float& height, float maxDistance,
                                             uint flags, uint creatureMask) const;
  SHeightAboveMesh GetHeightOfPointAboveMesh(CPFArea& area, const CVector3f& point, float& height,
                                             TObstructions obstructions, float maxDistance, uint flags,
                                             uint creatureMask) const;
  EResult GetCeilingHeightOfRegionAtPoint(const CVector3f& point, float& lowest, float& highest) const;
  EResult GetCeilingUpPosOfRegionAtPoint(const CVector3f& point, float& lowest, float& highest) const;

  // The start may be that far from the mesh.
  SRayCastResult NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction, float length,
                                float maxDistance) const;
  SRayCastResult NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction, float length,
                                float maxDistance, float radius, float height, uint flags, TObstructions obstructions,
                                const SPathFindObstructionEntityIdSet& entities, CPFArea::ENearGroundCheckFilter filter,
                                int area) const;
  SRayCastResult NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction, float length, int area,
                                float maxDistance) const;
  SRayCastResult NavMeshRayCast(const CVector3f& from, const CUnitVector3f& direction, float length,
                                float maxDistance, uint flags) const;
  SRayCastResult NavMeshRayCast(const CPFRegion& region, const CVector3f& from, const CUnitVector3f& direction,
                                float length, float radius, float height, uint flags, TObstructions obstructions,
                                const SPathFindObstructionEntityIdSet& entities) const;

  // A little higher for those that walk.
  CVector3f GetSearchAdjustedPointAR(const CPFArea& area, const CVector3f& point) const;
  CVector3f GetSearchAdjustedPointWR(const CVector3f& point) const;
  static CVector3f GetSearchAdjustedPointAR(const CPFArea& area, const CVector3f& point, uint flags, bool inAir);
  static CVector3f GetSearchAdjustedPointWR(const CVector3f& point, uint flags, bool inAir);

  bool Advance(); // whether there is another one after the way point it is on the way to now
  uint GetRegionFlags() const;
  uint GetCreatureMask() const;
  uint GetAvoidanceFilter() const;
  void SetAvoidanceFilter(uint filter);
  void SetFlyingCreatureHeightChangeWeight(float weight);
  void SetIgnorableObstructionFlags(const TObstructions& obstructions);
  float GetMinimumJumpDistance2D() const;
  void SetMinimumJumpDistance2D(float distance);
  void SetPositionToAvoid(const rstl::optional_object< CVector3f >& position, float distance);
  void ClearPositionToAvoid();

  bool ShouldJumpToNextPoint(const CVector3f& pos, float lookahead) const;
  CVector3f GetNextJumpDestination() const;
  float GetDistanceSquaredToNextJumpStart(const CVector3f& pos) const;
  bool ExecutingJump() const;
  bool NextPointIsInAirRegionOrAboveGround(float height) const;
  bool ShouldClearObstruction(const CVector3f& pos, float distance, TObstructions ignore) const;
  rstl::optional_object< CPathPoint > GetNextObstructionPoint(TObstructions ignore) const;
  float GetDistanceSquaredToNextStepUp(const CVector3f& pos) const;
  CPFRegion* GetNextReservedRegion(const CVector3f& pos, float distance, uint avoidance) const;

  bool SegmentOver(const CVector3f& pos) const;
  void GetSplineTangent(CVector3f& tangent, const CVector3f& pos) const;
  void GetSplinePoint(CVector3f& point, const CVector3f& pos) const;
  void GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, float lookahead) const;
  void GetPathHeading(CVector3f& heading, const CVector3f& pos) const;
  float DistanceToGoal(const CVector3f& pos) const;

  // The game inlines these; the names are guesses.
  inline CPFAreaManager& Areas() const { return *mAreas; }
  inline const TPoints& GetWayPoints() const { return mWayPoints; }
  inline TPoints& WayPoints() { return mWayPoints; }
  inline int GetCurrentWayPoint() const { return mCurWayPoint; }
  inline int GetNextWayPoint() const { return mCurWayPoint + 1 < mWayPoints.size() ? mCurWayPoint + 1 : mCurWayPoint; }
  inline const CPathPoint& GetNextPoint() const { return mWayPoints[GetNextWayPoint()]; }
  inline bool IsOver() const { return mCurWayPoint >= mWayPoints.size() - 1; }
  inline EPathSearchResult GetResult() const { return mResult; }
  inline bool HasJumps() const { return mHasJumps; }
  inline bool HasObstructions() const { return mHasObstructions; }
  inline bool HasAirRegions() const { return mHasAirRegions; }
  inline bool IsInAir() const { return mInAir; }
  inline void SetMaxStepUp(float height) { mMaxStepUp = height; }
  inline void SetInAir(bool inAir) { mInAir = inAir; }
  inline bool SearchesOtherAreas() const { return mSearchesOtherAreas; }
  inline void SetSearchesOtherAreas(bool searches) { mSearchesOtherAreas = searches; }
  inline void SetXC86(bool xc86) { xc86_ = xc86; }
  inline void SetXC7C(int xc7c) { xc7c_ = xc7c; }
  inline void SetCreatureMask(uint mask) { mCreatureMask = mask; }
  inline void SetObstructions(TObstructions obstructions) { mObstructions = obstructions; }
  inline int GetNumRemainingWayPoints() const { return mWayPoints.size() - GetNextWayPoint(); }
  inline int GetAreaIndex() const { return mArea; }
  inline float GetHeight() const { return mHeight; }
  inline float GetRadiusToExterior() const { return mRadiusToExterior; }
  inline void SetHeight(float height) { mHeight = height; }
  inline void SetRadius(float radius) {
    mRadius = radius;
    mRadiusToExterior = radius;
  }
  inline TUniqueId GetObstructionTarget() const { return mObstructionEntities.mIds[1]; }
  inline float GetMaxSearchRadiusOutsideRegion() const { return mMaxSearchRadiusOutsideRegion; }
  inline int GetRemainingWayPoints() const { return mWayPoints.size() - GetNextWayPoint(); } // the name is a guess
  inline bool Getxc83() const { return xc83_; }
  inline void SetMaxSearchRadiusOutsideRegion(float radius) { mMaxSearchRadiusOutsideRegion = radius; }
  inline uint GetFlags() const { return mFlags; }
  inline void SetFlags(uint flags) { mFlags = flags; }
  inline float GetHeightChangeWeight() const { return mHeightChangeWeight; }
  inline const TObstructions& GetObstructions() const { return mObstructions; }
  inline const TObstructions& GetIgnorableObstructions() const { return mIgnorableObstructions; }
  inline const SPathFindObstructionEntityIdSet& GetObstructionEntities() const { return mObstructionEntities; }
  inline CPFArea::ENearGroundCheckFilter GetNearGroundCheckFilter() const { return mNearGroundCheckFilter; }
  inline bool GetXC87() const { return mInAir; }
  inline void SetObstructionTarget(TUniqueId id) { mObstructionEntities.mIds[1] = id; }
  inline void SetAdjustPathHeights(const TAdjustPathHeights& adjust) { mAdjustPathHeights = adjust; }
  inline float GetPathLength() const { return mPathLength; }
  inline bool GetXC85() const { return mSearchesOtherAreas; } // by who asks for it

private:
  struct SFailedSearch { // the names are guesses
    int mFrom;
    int mTo;
    uint mTick;
    uint mFlags;
  };
  typedef rstl::reserved_vector< SFailedSearch, 10 > TFailedSearches;
  struct SPositionToAvoid { // the name is a guess
    inline SPositionToAvoid() {}
    inline SPositionToAvoid(const rstl::optional_object< CVector3f >& position, float distance)
    : mPosition(position), mDistance(distance) {}

    rstl::optional_object< CVector3f > mPosition;
    float mDistance;
  };

  EResult SearchMultiArea(const CVector3f& from, const CVector3f& to,
                          const rstl::optional_object< CVector3f >& direction);
  EResult SearchSingleArea(const CVector3f& from, const CVector3f& to,
                           const rstl::optional_object< CVector3f >& direction);
  bool Search(CPFArea& area, TRegions& fromRegions, const CVector3f& from, TRegions& toRegions, const CVector3f& to,
              const rstl::optional_object< CVector3f >& direction);
  bool PathExists(CPFArea& area, const CPFRegion& from, const CPFRegion& to, uint flags) const;
  EResult PathExists(CPFArea& area, const TRegions& from, const TRegions& to, uint flags) const;
  void CalculatePathLength();
  void SmoothMultiAreaPath(CPFArea& area, const CPFAreaLink& link);
  void SmoothMultiAreaFunnelPath(CPFArea& area, const CPFAreaLink& link);
  void AddVirtualEdgeOutofAreaLink(const CPFAreaLink& link, const CPathPoint& left, const CPathPoint& right,
                                   const CVector3f& point, const CVector3f& side, const CVector3f& direction,
                                   TEdges& edges) const;
  void AddVirtualFunnelEdge(const CPFRegion& region, const CPFLink& link, float width, const CPFNode& start,
                            TEdges& edges) const;
  void BuildFunnelPath(const TEdges& edges, int index, const CVector3f& apex, TPoints& points) const;
  void PatchForcedFunnelPoints(const TEdges& edges, TPoints& points) const;
  void AddFunnelPathPoint(const TEdges& edges, TPoints& points, const CPathPoint& point, const CPathEdge& edge) const;
  void EnsureMinimumJumpLengths();
  void ComputeFloorAndCeilingThroughLink(float ceiling, const CVector3f& floor, float& lowest, float& highest) const;
  SFailedSearch* FindFailedPathSearch(int from, int to);
  void ClearOldPriorFailedSearches(const CPFArea& area);
  void CacheFailedPathSearch(CPFArea& area, TRegions& from, TRegions& to);
  void GetSplinePoint(CVector3f& point, const CVector3f& pos, int waypoint) const;
  void GetSplinePointWithLookahead(CVector3f& point, const CVector3f& pos, int waypoint, float lookahead) const;

  // The game inlines these; the names are guesses.
  inline bool MovesInAir() const { return (mFlags & 6) != 0 && mInAir; }
  inline int FindRegions(CPFArea& area, TRegions& regions, const CVector3f& point, uint flags) const {
    return area.FindRegionsAR(regions, point, flags, mCreatureMask, mInAir, mObstructions, mObstructionEntities,
                              mNearGroundCheckFilter, CPFArea::kDR_Unknown1);
  }
  inline CPFRegion* FindClosestRegion(CPFArea& area, const CVector3f& point, uint flags, float maxDistance) const {
    return area.FindClosestRegionAR(point, flags, mCreatureMask, mInAir, maxDistance, mObstructions,
                                    mObstructionEntities, mNearGroundCheckFilter, CPFArea::kDR_Unknown1);
  }
  inline CPathPoint MakePoint(const CVector3f& point, int edge, int region, CPathPoint::EType type, float cost) const {
    return CPathPoint(mAreas, mArea, point, edge, region, type, -1, -1, cost);
  }
  inline CVector3f ToAreaAdjusted(const CPFArea& area, const CVector3f& point) const;
  inline float AvoidanceCost(const CVector3f& from, const CVector3f& to) const;
  inline bool AppendPath(TPoints& points, float cost) const;
  inline CPathPoint::EType GetWayTo(const CPFRegion& region, bool isObstructed) const;
  inline void AddEdgeAcross(const CPFRegion& region, const CPFLink& link, const CPFRegion* parent,
                            const CPFLink* parentLink, const CPFNode& node, const CVector2f& direction, float width,
                            bool atLeft, float cost, TEdges& edges) const;

  CPFAreaManager* mAreas;
  int mArea;
  TPoints mWayPoints;
  int mCurWayPoint;
  float mPathCost; // the names from here on are guesses where no function has them
  float mPathLength;
  EPathSearchResult mResult;
  rstl::vector< TResultCallback > mResultCallbacks;
  float mHeight;
  float mRadius;
  float mRadiusToExterior;
  float mMaxJumpUp;
  float mMaxJumpDown;
  float mMaxStepUp;
  float mJumpCost; // of regions one gets to in these ways
  float mLongJumpCost;
  float mTurnCost;
  float mObstructionCost;
  float mAvoidPositionCost;
  float mReservedCost;
  float mHeightChangeWeight;
  float mMaxSearchRadiusOutsideRegion;
  uint mFlags; // as those of the regions: 1 on foot, 2 in the air, 4 in water, 8 jumping, 0x10 climbing steps
  uint mCreatureMask;
  uint mAvoidanceFilter;
  float mAvoidanceCost;
  TObstructions mObstructions; // these are in the way
  TObstructions mIgnorableObstructions; // these can be cleared
  SPathFindObstructionEntityIdSet mObstructionEntities;
  CPFRegion::ERootPosition mRootPosition;
  float mMinimumJumpDistance2D;
  CPFArea::ENearGroundCheckFilter mNearGroundCheckFilter;
  float mMaxCeilingMargin;
  EPathFindBuilderType mBuilder;
  TFailedSearches mFailedSearches;
  TAdjustPathHeights mAdjustPathHeights;
  SPositionToAvoid mPositionToAvoid;
  int xc7c_; // 1: the way goes through every link
  bool mHasJumps;
  bool mHasObstructions;
  bool mHasStepsUp;
  bool xc83_;
  bool mHasAirRegions;
  bool mSearchesOtherAreas;
  bool xc86_;
  bool mInAir; // flies or swims above the ground, too

  friend struct SPathFindSearchLayout;
};
CHECK_SIZEOF(CPathFindSearch, 0xc88);

struct SPathFindSearchLayout {
  CHECK_OFFSETOF(CPathFindSearch, mCurWayPoint, 0xb18);
  CHECK_OFFSETOF(CPathFindSearch, mHeight, 0xb38);
  CHECK_OFFSETOF(CPathFindSearch, mFlags, 0xb70);
  CHECK_OFFSETOF(CPathFindSearch, mObstructionEntities, 0xb84);
  CHECK_OFFSETOF(CPathFindSearch, mFailedSearches, 0xba0);
  CHECK_OFFSETOF(CPathFindSearch, mAdjustPathHeights, 0xc48);
  CHECK_OFFSETOF(CPathFindSearch, mPositionToAvoid, 0xc68);
  CHECK_OFFSETOF(CPathFindSearch, mHasJumps, 0xc80);
};
