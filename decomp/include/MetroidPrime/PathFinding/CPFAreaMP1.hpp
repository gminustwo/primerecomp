#pragma once

#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/CPFRegionMP1.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// Shows the items of a vector: the GameCube game has these over the file's bytes.
template < typename T >
class prereserved_vector_mp1 {
public:
  inline prereserved_vector_mp1() : mSize(0), mData(nullptr) {}

  inline int size() const { return mSize; }
  inline T& operator[](int i) { return mData[i]; }
  inline const T& operator[](int i) const { return mData[i]; }
  inline T& back() { return mData[mSize - 1]; }
  // The names are guesses.
  inline void set(int size, T* data) {
    mSize = size;
    mData = size == 0 ? nullptr : data;
  }
  inline void set(rstl::vector< T >& items) { set(items.size(), items.data()); }

private:
  int mSize;
  T* mData;
};
CHECK_SIZEOF(prereserved_vector_mp1< int >, 0x10);

// A set of up to 512 regions.
class CPFBitSetMP1 {
public:
  inline CPFBitSetMP1() { Clear(); }
  inline void Clear() {
    for (int i = 0; i < 16; ++i) {
      mBits[i] = 0;
    }
  }
  inline void Add(int bit) { mBits[bit / 32] |= 1 << (bit & 31); }
  inline bool Test(int bit) const { return (mBits[bit / 32] >> (bit & 31)) & 1; }
  inline void Rmv(int bit) { mBits[bit / 32] &= ~(1 << (bit & 31)); }

private:
  uint mBits[16];
};
CHECK_SIZEOF(CPFBitSetMP1, 0x40);

// The regions a search still has to look at, the cheapest first.
class CPFOpenListMP1 {
public:
  CPFOpenListMP1();

  void Clear();
  void Push(CPFRegionMP1* region);
  CPFRegionMP1* Pop();
  void Pop(CPFRegionMP1* region);
  bool Test(CPFRegionMP1* region);

private:
  CPFBitSetMP1 mBitSet;
  CPFRegionMP1 mRegion; // the ring's beginning and end
  CPFRegionDataMP1 mRegionData;
};
CHECK_SIZEOF(CPFOpenListMP1, 0xe8);

class CPFAreaOctreeMP1 {
public:
  typedef prereserved_vector_mp1< CPFRegionMP1* > TRegionList; // the name is a guess

  CPFAreaOctreeMP1(CPFAreaMP1& area, CInputStream& in);
  // The children of a leaf aren't set.
  inline CPFAreaOctreeMP1(const CPFAreaOctreeMP1& other)
  : mIsLeaf(other.mIsLeaf), mBounds(other.mBounds), mCenter(other.mCenter), mRegions(other.mRegions) {
    if (!mIsLeaf) {
      for (int i = 0; i < 8; ++i) {
        mChildren[i] = other.mChildren[i];
      }
    }
  }

  uint GetChildIndex(const CVector3f& point) const;
  TRegionList* GetRegionList(const CVector3f& point);
  void GetRegionListList(rstl::reserved_vector< TRegionList*, 32 >& lists, const CVector3f& point, float padding);

  inline bool IsPointInsidePaddedAABox(const CVector3f& point, float padding) const {
    return point.GetX() >= mBounds.GetMinPoint().GetX() - padding &&
           point.GetX() <= mBounds.GetMaxPoint().GetX() + padding &&
           point.GetY() >= mBounds.GetMinPoint().GetY() - padding &&
           point.GetY() <= mBounds.GetMaxPoint().GetY() + padding &&
           point.GetZ() >= mBounds.GetMinPoint().GetZ() - padding &&
           point.GetZ() <= mBounds.GetMaxPoint().GetZ() + padding;
  }

private:
  bool mIsLeaf;
  CAABox mBounds;
  CVector3f mCenter;
  CPFAreaOctreeMP1* mChildren[8];
  TRegionList mRegions;
};
CHECK_SIZEOF(CPFAreaOctreeMP1, 0x78);

class CPFAreaVersionMP1 {
public:
  explicit CPFAreaVersionMP1(CInputStream& in);
};
CHECK_SIZEOF(CPFAreaVersionMP1, 1);

// The GameCube game's path finding data of a room.
class CPFAreaMP1 {
public:
  explicit CPFAreaMP1(CInputStream& in);
  ~CPFAreaMP1();

  CPFAreaOctreeMP1::TRegionList* GetOctreeRegionList(const CVector3f& point);
  int FindRegions(rstl::reserved_vector< CPFRegionMP1*, 4 >& regions, const CVector3f& point, uint flags,
                  uint indexMask);
  CPFRegionMP1* FindClosestRegion(const CVector3f& point, uint flags, uint indexMask, float padding);
  CVector3f FindClosestReachablePoint(rstl::reserved_vector< CPFRegionMP1*, 4 >& regions,
                                      const CVector3f& point, uint flags, uint indexMask);
  bool PathExists(const CPFRegionMP1* source, const CPFRegionMP1* destination, uint flags) const;

  inline const CTransform4f& GetTransform() const { return mTransform; }
  inline void SetTransform(const CTransform4f& xf) { mTransform = xf; }
  inline CVector3f GetClosestPoint() const { return mClosestPoint; }
  inline int GetNumRegions() const { return mRegions.size(); }
  inline CPFRegionMP1& GetRegion(int index) { return mRegions[index]; }
  inline CPFOpenListMP1& OpenList() { return mOpenList; }
  inline CPFBitSetMP1& ClosedSet() { return mClosedSet; }

  // What the file's numbers become when it is loaded. The names are guesses.
  inline const CPFNodeMP1* LoadedNode(long index) const { return mNodeItems.data() + index; }
  inline const CPFLinkMP1* LoadedLink(long index) const { return mLinkItems.data() + index; }
  inline CPFRegionDataMP1* LoadedRegionData(int index) { return mRegionData.data() + index; }
  inline CPFAreaOctreeMP1* LoadedOctree(int index) { return mOctreeItems.data() + index; }
  inline CPFRegionMP1** LoadedOctreeRegions(int index) { return mOctreeRegionItems.data() + index; }

private:
  float mBestPointDistSq;
  CVector3f mClosestPoint;
  rstl::vector< CVector3f > mPolyPoints;
  CPFAreaOctreeMP1::TRegionList* mCachedRegionList;
  CVector3f mCachedRegionListPoint;
  bool mHasCachedRegionList;
  int mRegionFindCookie;
  CPFBitSetMP1 mClosedSet;
  CPFOpenListMP1 mOpenList;
  CPFAreaVersionMP1 mVersion;
  rstl::vector< CPFNodeMP1 > mNodeItems;
  rstl::vector< CPFLinkMP1 > mLinkItems;
  rstl::vector< CPFRegionMP1 > mRegionItems;
  rstl::vector< CPFAreaOctreeMP1 > mOctreeItems;
  rstl::vector< CPFRegionMP1* > mOctreeRegionItems;
  rstl::vector< uint > mConnectionsGroundItems; // a bit for each pair of regions
  rstl::vector< uint > mConnectionsFlyersItems;
  prereserved_vector_mp1< CPFNodeMP1 > mNodes;
  prereserved_vector_mp1< CPFLinkMP1 > mLinks;
  prereserved_vector_mp1< CPFRegionMP1 > mRegions;
  prereserved_vector_mp1< CPFAreaOctreeMP1 > mOctree;
  CPFAreaOctreeMP1::TRegionList mOctreeRegions;
  prereserved_vector_mp1< uint > mConnectionsGround;
  prereserved_vector_mp1< uint > mConnectionsFlyers;
  rstl::vector< CPFRegionDataMP1 > mRegionData;
  CTransform4f mTransform;

  friend struct SPFAreaMP1Layout;
};
CHECK_SIZEOF(CPFAreaMP1, 0x290);

struct SPFAreaMP1Layout {
  CHECK_OFFSETOF(CPFAreaMP1, mRegionFindCookie, 0x38);
  CHECK_OFFSETOF(CPFAreaMP1, mOpenList, 0x80);
  CHECK_OFFSETOF(CPFAreaMP1, mNodeItems, 0x170);
  CHECK_OFFSETOF(CPFAreaMP1, mNodes, 0x1e0);
  CHECK_OFFSETOF(CPFAreaMP1, mRegionData, 0x250);
  CHECK_OFFSETOF(CPFAreaMP1, mTransform, 0x260);
};

const CFactoryFnReturn FPathFindAreaFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                               IObjectStore* store);
