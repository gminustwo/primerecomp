#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/CAreaConnectivityData.hpp"
#include "MetroidPrime/PathFinding/CAreaJumpLinkHeightData.hpp"
#include "MetroidPrime/PathFinding/CPFAreaLink.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "MetroidPrime/PathFinding/CPFAreaTree.hpp"
#include "MetroidPrime/PathFinding/CPFRegion.hpp"
#include "MetroidPrime/PathFinding/CPFRegionOpenList.hpp"
#include "MetroidPrime/PathFinding/NPathFindPoint.hpp"
#include "MetroidPrime/PathFinding/prereserved_vector.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/fixed_allocator.hpp"
#include "rstl/map.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_circular_buffer.hpp"
#include "rstl/set.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CVector2f;

// Which nodes in the open are looked at again.
class CDirtyInteriorNodePredicate {
public:
  virtual ~CDirtyInteriorNodePredicate();
  virtual bool operator()(const CPFNode& node) const = 0;
};

struct SNavMeshRayCastResult { // the names are guesses
  inline SNavMeshRayCastResult(const CVector3f& point, int region, bool hit) : mPoint(point), mRegion(region), mHit(hit) {}

  CVector3f mPoint;
  int mRegion; // -1 off the mesh
  bool mHit;   // whether it ended before its length
};
CHECK_SIZEOF(SNavMeshRayCastResult, 0x14);

// The path finding data of an area: regions to walk on or fly through, a tree to find them, and what is reachable from where.
class CPFArea {
public:
  // The values' names are guesses.
  enum ENearGroundCheckFilter { kNG_Unknown0, kNG_Any }; // with 0, only up to 30 above a region
  enum EDynamicRegionBehavior { kDR_Unknown0, kDR_Unknown1 }; // with 1, a region that was split stands for its parts
  enum EPointInRegions { kPI_Unknown0, kPI_InRegions };
  typedef TPathFindObstructions TObstructions;
  typedef rstl::reserved_circular_buffer< CPFNodeData*, 128 > TDirtyInteriorNodes; // the name is a guess
  typedef rstl::growable_reserved_vector< CPFRegion*, 64 > TRegions; // the name is a guess
  struct SRegionReservationsSetKey {
    inline SRegionReservationsSetKey(uint id, float priority) : mId(id), mPriority(priority) {}

    inline bool operator<(const SRegionReservationsSetKey& other) const {
      return mPriority != other.mPriority ? mPriority < other.mPriority : mId < other.mId;
    }

    uint mId;
    float mPriority; // the name is a guess: the lowest gets the region
  };

  CPFArea();
  CPFArea(CInputStream& in);
  CPFArea(const CPFArea& other);
  ~CPFArea();

  void Update(uint tick);
  void SetTransform(const CTransform4f& xf);
  CVector3f TransformToAR(const CVector3f& point) const; // to the area's space
  CVector3f TransformToWR(const CVector3f& point) const;

  CPFAreaTree::TRegionList* AreaTreeRegionList(const CVector3f& point);
  // In the area's space; null when there is none so near.
  CPFRegion* FindClosestRegionAR(const CVector3f& point, uint flags, uint creatureMask, bool a, float maxDistance,
                                 TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                 ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  // In the room's space.
  CPFRegion* FindClosestRegionWR(const CVector3f& point, uint flags, uint creatureMask, bool a, float maxDistance,
                                 TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                                 ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  bool IsPointInRegionsAR(const CVector3f& point, uint flags, uint creatureMask, bool a, TObstructions obstructions,
                          const SPathFindObstructionEntityIdSet& entities, ENearGroundCheckFilter filter,
                          EDynamicRegionBehavior dynamicRegions);
  bool IsPointInRegionsWR(const CVector3f& point, uint flags, uint creatureMask, bool a, TObstructions obstructions,
                          const SPathFindObstructionEntityIdSet& entities, ENearGroundCheckFilter filter,
                          EDynamicRegionBehavior dynamicRegions);
  int FindRegionsAR(TRegions& regions, const CVector3f& point, uint flags, uint creatureMask, bool a,
                    TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                    ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  int FindRegionsWR(TRegions& regions, const CVector3f& point, uint flags, uint creatureMask, bool a,
                    TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                    ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  int FindRegionsAR(TRegions& regions, const CAABox& box, uint flags, uint creatureMask, bool a,
                    TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                    ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  int FindRegionsWR(TRegions& regions, const CAABox& box, uint flags, uint creatureMask, bool a,
                    TObstructions obstructions, const SPathFindObstructionEntityIdSet& entities,
                    ENearGroundCheckFilter filter, EDynamicRegionBehavior dynamicRegions);
  rstl::optional_object< CVector3f >
  FindClosestReachableRegionCentroidAR(const TRegions& from, const CVector3f& point, float maxDistance, uint flags,
                                       uint creatureMask, TObstructions obstructions,
                                       const SPathFindObstructionEntityIdSet& entities, const SJumpHeightInfo& jump);
  rstl::optional_object< CVector3f >
  FindClosestReachableRegionCentroidWR(const TRegions& from, const CVector3f& point, float maxDistance, uint flags,
                                       uint creatureMask, TObstructions obstructions,
                                       const SPathFindObstructionEntityIdSet& entities, const SJumpHeightInfo& jump);
  rstl::optional_object< CVector3f >
  FindClosestReachablePointAR(const TRegions& from, const TRegions& to, EPointInRegions inRegions,
                              const CVector3f& point, uint flags, uint creatureMask, bool a, TObstructions obstructions,
                              const SPathFindObstructionEntityIdSet& entities, const SJumpHeightInfo& jump);
  rstl::optional_object< CVector3f >
  FindClosestReachablePointWR(const TRegions& from, const TRegions& to, EPointInRegions inRegions,
                              const CVector3f& point, uint flags, uint creatureMask, bool a, TObstructions obstructions,
                              const SPathFindObstructionEntityIdSet& entities, const SJumpHeightInfo& jump);
  bool PathExists(const CPFRegion* from, const CPFRegion* to, uint flags, const SJumpHeightInfo& jump) const;
  // How far one can go from a point of the region.
  SNavMeshRayCastResult NavMeshRayCast(const CPFRegion& region, const CVector3f& from, const CVector2f& direction,
                                       float length, float radius, float height, uint flags, TObstructions obstructions,
                                       const SPathFindObstructionEntityIdSet& entities) const;
  bool LineOfSightExists(const CPFRegion* from, const CPFRegion* to) const;

  CPFRegion* GetRegion(int index) const;
  int AllocateDynamicRegionId();
  void AddDynamicRegion(CPFRegion* region);
  void RemoveDynamicRegion(CPFRegion* region);
  void NotifyRevertedToStatic(const CPFRegion& region);
  rstl::single_ptr< ISlot > ConnectRegionRevertedToStatic(const TFunctorR< void, const CPFArea&, const int >& callback);
  rstl::single_ptr< ISlot >
  ConnectDynamicRegionAdded(const TFunctorR< void, const CPFArea&, const CPFRegion& >& callback);
  rstl::single_ptr< ISlot >
  ConnectDynamicRegionRemoved(const TFunctorR< void, const CPFArea&, const CPFRegion& >& callback);

  // Creatures wait in line for a region.
  int GetReservationCountForRegion(int region) const;
  void RequestRegionReservation(int region, uint id, float priority);
  void ReleaseRegionReservation(int region, uint id);
  bool CanUseReservedRegion(int region, uint id) const;

  void DirtyInteriorNodeDynamicRadius_if(const CDirtyInteriorNodePredicate& predicate);
  void UpdateInteriorNodeDynamicRadius(CPFNode& node);
  TDirtyInteriorNodes::const_iterator FindDirtyInteriorNode(CPFNode& node); // the end when it isn't there
  TDirtyInteriorNodes::const_iterator FindDirtyInteriorNode(const CPFNodeData* data);
  void SetInteriorNodeDynamicRadiusDirty(CPFNode& node, bool dirty);
  void RequestUpdateInteriorNodeRadiusToExterior(CPFNodeData* data);
  void NotifyInteriorNodeConstraintAdded(const CPFNode& node);
  void NotifyInteriorNodeConstraintRemoved(const CPFNode& node);

  const CPFAreaLink& GetAreaLinkByIndex(int index) const;
  CPFAreaLink& AreaLinkByIndex(int index) const;
  const CPFAreaLink* GetAreaLinkById(int id) const;
  bool HasLinkToPathFindArea(int area) const;
  void AddAreaLink(const CPFAreaLink& link);
  void RemoveAreaLink(int id);
  void RemoveAllAreaLinksToAreaById(int area);

  int GetPointIndex(const NPathFindPoint::CPFPoint& point) const;
  bool PointPathExists(int from, int to) const;
  bool PointPathExists(const NPathFindPoint::CPFPoint* from, const NPathFindPoint::CPFPoint* to) const;

  static int CurrentVersion();
  static uint ResType();

  inline int GetIndex() const { return mIndex; } // the names are guesses
  inline void SetIndex(int index) { mIndex = index; }
  inline TUniqueId GetComponentId() const { return TUniqueId(uint(x239f0_)); } // guess: of what stands for it
  inline void SetComponentId(TUniqueId id) { x239f0_ = int(id.GetRaw()); }
  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline uint GetTick() const { return mTick; }
  inline const CVector3f& GetClosestPoint() const { return mClosestPoint; }
  inline CPFRegionIdSet& ClosedSet() { return mClosedSet; }
  inline CPFRegionOpenList& OpenList() { return mOpenList; }
  inline int GetNumDynamicRegions() const { return mDynamicRegions.size(); }
  inline float GetX14a7c() const { return x14a7c_; }
  inline CPFNode* LoadedNodes() { return mNodeItems.data(); }
  inline const CPFNode* LoadedNodes() const { return mNodeItems.data(); }
  inline CPFLink* LoadedLinks() { return mLinkItems.data(); }
  inline const CPFLink* LoadedLinks() const { return mLinkItems.data(); }
  inline CPFRegionData* LoadedRegionData() { return mRegionData.data(); }
  inline CPFAreaTree* LoadedTree() { return mTreeItems.data(); }
  inline const CPFAreaTree* LoadedTree() const { return mTreeItems.data(); }
  inline CPFRegion** LoadedTreeRegions() { return mTreeRegionItems.data(); }
  inline CPFRegion* const* LoadedTreeRegions() const { return mTreeRegionItems.data(); }
  inline int* LoadedPointLinks() const { return mPointLinks.data(); }
  inline float* LoadedPointLinkCosts() const { return mPointLinkCosts.data(); }
  inline int GetNumRegions() const { return mRegions.size(); }
  inline int GetNumPoints() const { return mPoints.size(); }
  inline const NPathFindPoint::CPFPoint& GetPoint(int index) const { return mPoints[index]; }
  inline NPathFindPoint::CPFPointSearchList* PointSearchList() const { return mPointSearchList.get(); }
  inline rstl::vector< CPFAreaLink >& AreaLinks() { return mAreaLinks; }

private:
  typedef rstl::set< SRegionReservationsSetKey > TReservationSet;
  typedef rstl::fixed_allocator< 32, 72 > TReservationsAllocator;
  typedef rstl::map< int, TReservationSet, rstl::less< int >, TReservationsAllocator > TReservations;
  typedef rstl::fixed_allocator< 1024, 48 > TDynamicRegionsAllocator;
  typedef rstl::map< int, CPFRegion*, rstl::less< int >, TDynamicRegionsAllocator > TDynamicRegions;

  bool CheckCreatureFlagsAndNearGround(const CPFRegion* region, const CVector3f& point, uint flags, bool a,
                                       ENearGroundCheckFilter filter) const;
  // The game inlines these; the names are guesses.
  inline void GatherRegions(TRegions& out, CPFRegion* region, bool splitUp) const;
  inline bool VisitRegion(CPFRegion* region) const;
  inline CAABox InteriorNodeBounds(const CPFNode& node) const;

  float mBestPointDistSq;
  CVector3f mClosestPoint;
  rstl::vector< CVector3f > mPolyPoints;
  CPFAreaTree::TRegionList* mCachedRegionList;
  CVector3f mCachedPoint;
  bool mHasCachedRegionList;
  int mRegionFindCookie;
  CPFRegionIdSet mClosedSet;
  CPFRegionOpenList mOpenList;
  rstl::vector< CPFNode > mNodeItems;
  rstl::vector< CPFNodeData > mNodeDataItems;
  rstl::vector< CPFLink > mLinkItems;
  rstl::vector< CPFRegion > mRegionItems;
  rstl::vector< CPFAreaTree > mTreeItems;
  rstl::vector< CPFRegion* > mTreeRegionItems;
  prereserved_vector< CPFNode > mNodes;
  prereserved_vector< CPFNodeData > mNodeData;
  prereserved_vector< CPFLink > mLinks;
  prereserved_vector< CPFRegion > mRegions;
  prereserved_vector< CPFAreaTree > mTree;
  prereserved_vector< CPFRegion* > mTreeRegions;
  rstl::single_ptr< CPathConnectivityData > mConnectivity;
  rstl::single_ptr< CVisibilityConnectivityData > mVisibility;
  rstl::single_ptr< CAreaJumpLinkHeightData > mJumpLinkHeights;
  rstl::vector< CPFRegionData > mRegionData;
  float mNodeInfluenceRadius; // the name is a guess: of what stands at a node
  float x14a7c_;
  rstl::vector< int > mInteriorNodeData; // indices
  TDirtyInteriorNodes mDirtyInteriorNodes;
  rstl::optional_object< CAABox > mConstraintsAdded; // where, since the last update
  rstl::optional_object< CAABox > mConstraintsRemoved;
  TReservations mReservations;
  TReservationsAllocator::memory mReservationsMemory;
  TDynamicRegions mDynamicRegions;
  TDynamicRegionsAllocator::memory mDynamicRegionsMemory;
  TSignalR< void, const CPFArea&, const int > mRegionRevertedToStatic;
  TSignalR< void, const CPFArea&, const CPFRegion& > mDynamicRegionAdded;
  TSignalR< void, const CPFArea&, const CPFRegion& > mDynamicRegionRemoved;
  CTransform4f mTransform;
  uint mTick;
  int mIndex;
  int x239f0_;
  rstl::vector< CPFAreaLink > mAreaLinks;
  int mNextDynamicRegionId;
  rstl::vector< NPathFindPoint::CPFPoint > mPointItems;
  rstl::vector< int > mPointLinkItems;
  rstl::vector< float > mPointLinkCostItems;
  rstl::vector< uint > mPointConnectionItems;
  prereserved_vector< NPathFindPoint::CPFPoint > mPoints;
  prereserved_vector< int > mPointLinks;
  prereserved_vector< float > mPointLinkCosts;
  prereserved_vector< uint > mPointConnections; // bits, for each pair of points
  rstl::single_ptr< NPathFindPoint::CPFPointSearchList > mPointSearchList;

  friend struct SPFAreaLayout;
};
CHECK_SIZEOF(CPFArea, 0x23a98);

struct SPFAreaLayout {
  CHECK_OFFSETOF(CPFArea, mCachedPoint, 0x28);
  CHECK_OFFSETOF(CPFArea, mOpenList, 0xa470);
  CHECK_OFFSETOF(CPFArea, mNodeItems, 0x14990);
  CHECK_OFFSETOF(CPFArea, mTree, 0x14a30);
  CHECK_OFFSETOF(CPFArea, mRegionData, 0x14a68);
  CHECK_OFFSETOF(CPFArea, mDirtyInteriorNodes, 0x14a90);
  CHECK_OFFSETOF(CPFArea, mConstraintsRemoved, 0x14ec4);
  CHECK_OFFSETOF(CPFArea, mReservations, 0x14ee0);
  CHECK_OFFSETOF(CPFArea, mDynamicRegions, 0x15910);
  CHECK_OFFSETOF(CPFArea, mRegionRevertedToStatic, 0x23940);
  CHECK_OFFSETOF(CPFArea, mTransform, 0x239b8);
  CHECK_OFFSETOF(CPFArea, mIndex, 0x239ec);
  CHECK_OFFSETOF(CPFArea, mPointItems, 0x23a10);
  CHECK_OFFSETOF(CPFArea, mPointSearchList, 0x23a90);
};

inline CPFArea* CPFAreaManager::FindArea(int area) const {
  if (area != -1) {
    for (int i = 0; i < mAreas.size(); ++i) {
      if (mAreas[i]->GetIndex() == area) {
        return mAreas[i];
      }
    }
  }
  return nullptr;
}

const CFactoryFnReturn FPathFindAreaFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                            IObjectStore* store);
