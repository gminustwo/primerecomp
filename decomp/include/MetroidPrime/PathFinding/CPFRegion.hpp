#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CLineSeg;
class COBBox;
class CPFArea;
class CPFRegion;
class CVector2f;

enum EPathFindObstructions : int { kPFO_Max = 6 };
extern const TUniqueId kInvalidPFGameUniqueId;

// Who doesn't count as in the way: itself and its target.
struct SPathFindObstructionEntityIdSet {
  inline SPathFindObstructionEntityIdSet() {
    mIds[0] = kInvalidPFGameUniqueId;
    mIds[1] = kInvalidPFGameUniqueId;
  }

  TUniqueId mIds[2];

  // The name is a guess.
  inline bool Contains(TUniqueId id) const {
    return id != kInvalidPFGameUniqueId && (mIds[1] == id || mIds[0] == id);
  }
};

typedef rstl::enum_bit_field< EPathFindObstructions, uchar, kPFO_Max > TPathFindObstructions; // the name is a guess

class CPFNode;

// How close to a node one may come, and what stands there.
class CPFNodeData {
public:
  explicit CPFNodeData(CInputStream& in);
  CPFNodeData(CPFNode* node, bool exterior);
  CPFNodeData(const CPFNodeData& other); // only the radius

  void SetObstructionCount(EPathFindObstructions obstruction, signed char count);
  signed char GetObstructionCount(EPathFindObstructions obstruction) const;

  // The names are guesses.
  inline float GetStaticRadius() const { return mStaticRadius; }
  inline float GetDynamicRadius() const { return mDynamicRadius; }
  inline void SetDynamicRadius(float radius) { mDynamicRadius = radius; }
  inline void SetObstructedBy(TUniqueId id) { mObstructedBy = id; }
  inline TUniqueId GetObstructedBy() const { return mObstructedBy; }

private:
  CPFNode* mNode;
  float mStaticRadius; // to the exterior, 1000 where it isn't known
  float mDynamicRadius;
  TUniqueId mObstructedBy;
  signed char mObstructionCounts[kPFO_Max];

  friend class CPFArea;
  friend class CPFNode;
  friend class CPFRegion;
};
CHECK_SIZEOF(CPFNodeData, 0x20);

// A corner of a region, with the normal of the edge that begins there.
class CPFNode {
public:
  explicit CPFNode(CInputStream& in);
  explicit CPFNode(const CVector3f& position);
  CPFNode(const CPFNode& other); // without its data

  void SetDynamicRadiusToExterior(float radius);
  bool HasAnyObstruction() const;
  bool HasAnyObstruction(TPathFindObstructions ignore, const SPathFindObstructionEntityIdSet& entities) const;
  void ModifyObstructionCount(CPFArea& area, EPathFindObstructions obstruction, signed char delta);
  void SetObstructedByEntityId(TUniqueId id);

  inline const CVector3f& GetPos() const { return mPosition; }
  inline const CVector3f& GetNormal() const { return mNormal; }
  inline void SetNormal(const CVector3f& normal) { mNormal = normal; }
  inline CPFNodeData* Data() const { return mData; }
  inline int GetDataIndex() const { return mDataIndex; } // the name is a guess

private:
  CVector3f mPosition;
  CVector3f mNormal;
  int mDataIndex; // in the file; below 0 without data
  CPFNodeData* mData;

  friend class CPFArea;
  friend class CPFRegion;
};
CHECK_SIZEOF(CPFNode, 0x28);

// From one region to the next.
class CPFLink {
public:
  // The values' names are guesses. The last two count among the region's off-mesh nodes.
  enum ELinkType { kLT_Edge, kLT_OffMeshPoint, kLT_OffMeshEdge };

  explicit CPFLink(CInputStream& in);
  CPFLink(int node, int region, float width, ELinkType type);

  inline int GetNode() const { return mNode; }
  inline int GetRegion() const { return mRegion; }
  inline float Get2dWidth() const { return m2dWidth; }
  inline float GetOO2dWidth() const { return mOO2dWidth; }
  inline ELinkType GetType() const { return mType; }
  inline bool IsOffMesh() const { return mType == kLT_OffMeshPoint || mType == kLT_OffMeshEdge; }
  inline void Set2dWidth(float width) { // the name is a guess
    m2dWidth = width;
    mOO2dWidth = 1.f / width;
  }

private:
  int mNode;
  int mRegion;
  float m2dWidth;
  float mOO2dWidth;
  ELinkType mType;
};
CHECK_SIZEOF(CPFLink, 0x14);

// What a search keeps about a region.
class CPFRegionData {
public:
  CPFRegionData();

  void Setup(CPFRegion* parent, int link, const CVector3f& point, float g, float h);
  void Setup(CPFRegion* parent, const CVector3f& point, float g);

  inline void SetBestPoint(const CVector3f& point) { mBestPoint = point; }
  inline const CVector3f& GetBestPoint() const { return mBestPoint; }
  inline void SetBestDistanceSquared(float distance) { mBestPointDistSq = distance; }
  inline float GetBestDistanceSquared() const { return mBestPointDistSq; }
  // The names are guesses.
  inline float GetCost() const { return mCost; }
  inline int GetCookie() const { return mCookie; }
  inline void SetCookie(int cookie) { mCookie = cookie; }
  inline CPFRegion* GetParent() const { return mParent; }
  inline void SetParent(CPFRegion* parent) { mParent = parent; }
  inline float GetG() const { return mG; }
  inline const CVector3f& GetPoint() const { return mPoint; }
  inline CPFRegion* GetNext() const { return mNext; }
  inline void SetNext(CPFRegion* region) { mNext = region; }
  inline int GetParentLink() const { return mParentLink; }
  inline void SetParentLink(int link) { mParentLink = link; }
  inline uint GetAvoidanceFlags() const { return mAvoidanceFlags; }
  inline void AddAvoidanceFlags(uint flags) { mAvoidanceFlags |= flags; }
  inline void RemoveAvoidanceFlags(uint flags) { mAvoidanceFlags &= ~flags; }
  inline CPFRegion* GetOpenPrevious() const { return mOpenPrevious; }
  inline void SetOpenPrevious(CPFRegion* region) { mOpenPrevious = region; }
  inline CPFRegion* GetOpenNext() const { return mOpenNext; }
  inline void SetOpenNext(CPFRegion* region) { mOpenNext = region; }

private:
  float mBestPointDistSq;
  CVector3f mBestPoint;
  uchar x10_; // whether the best point is right above or below the region
  int mCookie;
  float mCost;
  float mG;
  float mH;
  CVector3f mPoint;
  CPFRegion* mParent;
  CPFRegion* mNext; // on the way found
  CPFRegion* mOpenPrevious; // in the ring of a CPFRegionOpenList
  CPFRegion* mOpenNext;
  int mParentLink; // once the way is found, the one to the next region
  uint mAvoidanceFlags;

  friend class CPFRegion;
};
CHECK_SIZEOF(CPFRegionData, 0x58);

struct SPFDynamicRegionData;

// One of an area's convex polygons to walk on, or the space above it. Where something dynamic stands, it is split into smaller ones.
class CPFRegion {
public:
  enum ERootPosition { kRP_Unknown0, kRP_Bottom, kRP_Top }; // the names are Prime 3's
  enum EEdgeIntersectionBehavior { kEI_Unknown0, kEI_NotAtStart }; // the values' names are guesses

  CPFRegion();
  CPFRegion(CPFArea& area, CInputStream& in);
  CPFRegion(CPFArea& area, const CPFRegion& other, const CPFArea& otherArea);
  ~CPFRegion();

  bool IsPointInside(const CVector3f& point) const;
  float PointHeight(const CVector3f& point) const;
  bool FindClosestPointOnPolygon(const rstl::vector< CVector3f >& polyPoints, const CVector3f& normal,
                                 const CVector3f& point, bool excludePolyPoints);
  bool FindBestPoint(rstl::vector< CVector3f >& polyPoints, const CVector3f& point, uint flags, bool a, float paddingSq);
  void DropToGround(CVector3f& point) const;
  const CPFNode& GetLeftLinkNode(const CPFLink& link) const;
  const CPFNode& GetRightLinkNode(const CPFLink& link) const;
  const CPFLink* GetLinkForNode(int node) const;
  const CPFLink* GetLinkForOffMeshNode(int node) const;
  int GetLinkToRegion(int region) const; // -1 when there is none
  int GetOverlappingLink(const CPFLink& link, const CPFRegion& region, float radius); // the same
  CVector3f GetLinkMidPoint(const CPFLink& link) const;
  float GetLinkHeightDelta(const CPFLink& link) const;
  void GetAdjustedLinkPoints(const CPFLink& link, CVector3f& left, CVector3f& right, float radius,
                             TPathFindObstructions ignore, const SPathFindObstructionEntityIdSet& entities) const;
  bool CanFitThroughLink(const CPFArea& area, const CPFLink& link, float radius, TPathFindObstructions ignore,
                         const SPathFindObstructionEntityIdSet& entities) const;
  bool HasAnyObstruction() const;
  bool HasAnyObstruction(const TPathFindObstructions& ignore, const SPathFindObstructionEntityIdSet& entities) const;
  CVector3f FitThroughLink2d(const CVector3f& source, const CPFLink& link, const CVector3f& destination,
                             float radius) const;
  CVector3f FitThroughLink3d(const CVector3f& source, const CPFLink& link, const CVector3f& destination, float radius,
                             float height, float halfHeight) const;
  bool HasIntersectionWithLink(const CVector3f& source, const CVector2f& direction, const CPFLink& link) const;
  bool GetIntersectionWithLineSegment(const CVector3f& source, const CVector2f& direction, const CPFNode& start,
                                      const CPFNode& end, CVector3f& point) const;
  bool GetIntersectionWithLink(const CVector3f& source, const CVector2f& direction, const CPFLink& link,
                               CVector3f& point) const;
  bool GetFirstRegionIntersectionPoint(const CVector3f& source, const CVector2f& direction, CVector3f& point) const;
  bool GetFirstRegionIntersectionPoint(const CVector3f& source, const CVector2f& direction,
                                       EEdgeIntersectionBehavior behavior, CVector3f& point, int& edge) const;
  void ModifyObstructionCount(CPFArea& area, EPathFindObstructions obstruction, signed char delta);
  void SetObstructedByEntityId(TUniqueId id);
  void TransferObstructedByEntityId(TUniqueId from, TUniqueId to);
  int GetObstructionCount(EPathFindObstructions obstruction) const;
  bool HasObstruction(EPathFindObstructions obstruction) const;
  void ClearAllObstructions(CPFArea& area);
  bool IsContainedBy(const COBBox& box) const;
  void GetLeafRegions(rstl::vector< rstl::ncrc_ptr< CPFRegion > >& regions) const;
  rstl::ncrc_ptr< CPFRegion > GetLeafRegionAtPoint(const CVector3f& point) const;
  bool HasNodeAtPosition(const CVector3f& position);
  static rstl::ncrc_ptr< CPFRegion > CreateDynamicRegion(CPFArea& area, const CPFRegion& region);
  void CalculateCentroidForDynamicRegion();
  void CalculateBoundsForDynamicRegion();
  void CalculateNodeNormalsForDynamicRegion();
  void CalculateLinkWidthsForDynamicRegion();
  void RevertToStaticRegion(CPFArea& area);
  bool IsClippedBy(const COBBox& box, const rstl::reserved_vector< CLineSeg, 4 >& edges) const; // edges of the box
  // Into two regions, the first on the box's side of its edge. False when the edge doesn't cross it.
  bool SplitAlongBoxEdge(CPFArea& area, CLineSeg edge, const COBBox& box);
  bool SplitForDynamicObstruction(CPFArea& area, const COBBox& box, const rstl::reserved_vector< CLineSeg, 4 >& edges,
                                  EPathFindObstructions obstruction, TUniqueId id);
  void SetupNodeDataAndOffMeshLinksForDynamicLeafRegions(
      CPFArea& area, rstl::reserved_vector< rstl::ncrc_ptr< CPFNodeData >, 108 >& nodeData); // of all parts
  void AddOffMeshLinksForDynamicRegion(const CPFRegion& whole);
  void RemoveDynamicRegions(CPFArea& area);

  inline CPFRegionData* Data() const { return mData; }
  inline void SetData(CPFRegionData* data) { mData = data; } // the name is a guess
  inline const CAABox& GetBounds() const { return mBounds; }
  inline int GetX5c() const { return x5c_; }
  inline int GetStaticIndex() const; // of the region it is a part of, or its own
  inline int GetIndex() const { return mRegionIdx; }
  inline TUniqueId GetObstructedBy() const { return mObstructedBy; }
  inline const SPFDynamicRegionData* GetDynamicData() const { return mDynamicData.get(); }
  inline uint GetFlags() const { return mFlags; }
  inline float GetHeight() const { return mHeight; }
  inline const CVector3f& GetNormal() const { return mNormal; }
  inline const CVector3f& GetCentroid() const { return mCentroid; }
  inline void SetCentroid(const CVector3f& centroid) { mCentroid = centroid; }
  // The names are guesses. A region that was split has nodes and links of its own.
  inline int GetNumNodes() const;
  inline const CPFNode& GetNode(int index) const;
  inline CPFNode& Node(int index);
  inline int GetNumOffMeshNodes() const;
  inline const CPFNode& GetOffMeshNode(int index) const;
  inline int GetNumLinks() const;
  inline const CPFLink& GetLink(int index) const;
  inline bool HasChildren() const;
  inline bool IsLeaf() const; // of the dynamic ones: not split again
  template < typename F >
  inline void ForEachLeafNode(const F& function); // of its own ones
  template < typename F >
  inline void ForEachDynamicNodeData(const F& function);

private:
  int mNumNodes;
  CPFNode* mStartNode;
  int mNumOffMeshNodes;
  CPFNode* mOffMeshNodes;
  rstl::ncrc_ptr< SPFDynamicRegionData > mDynamicData;
  int mNumLinks;
  CPFLink* mStartLink;
  uint mFlags; // as in the GameCube game: who can go there, from bit 16 on by the creature's index
  float mHeight;
  float mDepth; // how far below the ground still counts; the name is a guess
  CVector3f mNormal;
  int mRegionIdx; // -10000 and below for dynamic ones
  int x5c_;
  CVector3f mCentroid;
  CAABox mBounds;
  signed char mObstructionCounts[kPFO_Max];
  TUniqueId mObstructedBy;
  CPFRegionData* mData;

  friend struct SPFRegionLayout;
};
CHECK_SIZEOF(CPFRegion, 0x98);

struct SPFRegionLayout {
  CHECK_OFFSETOF(CPFRegion, mDynamicData, 0x20);
  CHECK_OFFSETOF(CPFRegion, mFlags, 0x40);
  CHECK_OFFSETOF(CPFRegion, mRegionIdx, 0x58);
  CHECK_OFFSETOF(CPFRegion, mBounds, 0x6c);
  CHECK_OFFSETOF(CPFRegion, mObstructedBy, 0x8c);
  CHECK_OFFSETOF(CPFRegion, mData, 0x90);
};

struct SPFDynamicRegionData {
  inline explicit SPFDynamicRegionData(int staticRegion) : mStaticRegion(staticRegion) {}
  ~SPFDynamicRegionData();

  void AddNode(const CPFNode& node, const CPFRegion& region, int index);
  void AddOffMeshNode(const CPFNode& node, const CPFRegion& region, int index);

  rstl::growable_reserved_vector< CPFNode, 12 > mNodes;
  rstl::growable_reserved_vector< CPFNode, 12 > mOffMeshNodes;
  rstl::growable_reserved_vector< rstl::ncrc_ptr< CPFNodeData >, 12 > mNodeData;
  rstl::growable_reserved_vector< CPFLink, 12 > mLinks;
  rstl::reserved_vector< rstl::ncrc_ptr< CPFRegion >, 2 > mChildren;
  int mStaticRegion; // the index of the one it is a part of
};
CHECK_SIZEOF(SPFDynamicRegionData, 0x640);
CHECK_OFFSETOF(SPFDynamicRegionData, mNodeData, 0x410);
CHECK_OFFSETOF(SPFDynamicRegionData, mLinks, 0x4f8);
CHECK_OFFSETOF(SPFDynamicRegionData, mChildren, 0x610);

inline int CPFRegion::GetNumNodes() const {
  return mDynamicData && mDynamicData->mNodes.size() != 0 ? mDynamicData->mNodes.size() : mNumNodes;
}
inline const CPFNode& CPFRegion::GetNode(int index) const {
  return mDynamicData && mDynamicData->mNodes.size() != 0 ? mDynamicData->mNodes[index] : mStartNode[index];
}
inline CPFNode& CPFRegion::Node(int index) {
  return mDynamicData && mDynamicData->mNodes.size() != 0 ? mDynamicData->mNodes[index] : mStartNode[index];
}
inline int CPFRegion::GetNumOffMeshNodes() const {
  return mDynamicData && mDynamicData->mOffMeshNodes.size() != 0 ? mDynamicData->mOffMeshNodes.size() : mNumOffMeshNodes;
}
inline const CPFNode& CPFRegion::GetOffMeshNode(int index) const {
  return mDynamicData && mDynamicData->mOffMeshNodes.size() != 0 ? mDynamicData->mOffMeshNodes[index]
                                                                 : mOffMeshNodes[index];
}
inline int CPFRegion::GetNumLinks() const {
  return mDynamicData && mDynamicData->mLinks.size() != 0 ? mDynamicData->mLinks.size() : mNumLinks;
}
inline const CPFLink& CPFRegion::GetLink(int index) const {
  return mDynamicData && mDynamicData->mLinks.size() != 0 ? mDynamicData->mLinks[index] : mStartLink[index];
}
inline int CPFRegion::GetStaticIndex() const { return mDynamicData ? mDynamicData->mStaticRegion : mRegionIdx; }
inline bool CPFRegion::HasChildren() const { return mDynamicData && mDynamicData->mChildren.size() != 0; }
inline bool CPFRegion::IsLeaf() const { return mDynamicData && mDynamicData->mChildren.size() == 0; }
template < typename F >
inline void CPFRegion::ForEachLeafNode(const F& function) {
  if (IsLeaf()) {
    for (CPFNode& node : mDynamicData->mNodes) {
      function(node);
    }
  }
}
template < typename F >
inline void CPFRegion::ForEachDynamicNodeData(const F& function) {
  if (mDynamicData) {
    for (const rstl::ncrc_ptr< CPFNodeData >& data : mDynamicData->mNodeData) {
      function(data.get());
    }
  }
}
