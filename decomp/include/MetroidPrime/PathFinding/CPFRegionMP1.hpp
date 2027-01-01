#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class CPFAreaMP1;
class CPFRegionMP1;

// A corner of a region, with the normal of the edge that begins there.
class CPFNodeMP1 {
public:
  explicit CPFNodeMP1(CInputStream& in);

  inline const CVector3f& GetPos() const { return mPosition; }
  inline const CVector3f& GetNormal() const { return mNormal; }

private:
  CVector3f mPosition;
  CVector3f mNormal;
};
CHECK_SIZEOF(CPFNodeMP1, 0x18);

// From one region to the next, through the edge that begins at a node.
class CPFLinkMP1 {
public:
  explicit CPFLinkMP1(CInputStream& in);

  inline int GetNode() const { return mNode; }
  inline int GetRegion() const { return mRegion; }
  inline float Get2dWidth() const { return m2dWidth; }
  inline float GetOO2dWidth() const { return mOO2dWidth; }

private:
  int mNode;
  int mRegion;
  float m2dWidth;
  float mOO2dWidth;
};
CHECK_SIZEOF(CPFLinkMP1, 0x10);

// What a search keeps about a region.
class CPFRegionDataMP1 {
public:
  CPFRegionDataMP1();

  inline void SetOpenLess(CPFRegionMP1* region) { mOpenLess = region; }
  inline CPFRegionMP1* GetOpenLess() { return mOpenLess; }
  inline void SetOpenMore(CPFRegionMP1* region) { mOpenMore = region; }
  inline CPFRegionMP1* GetOpenMore() { return mOpenMore; }
  inline float GetCost() { return mCost; }
  inline CPFRegionMP1* GetParent() { return mParent; }
  inline void Setup(CPFRegionMP1* region, float g) {
    mParent = region;
    mG = g;
    mCost = mG + mH;
  }
  inline void Setup(CPFRegionMP1* region, float g, float h) {
    mParent = region;
    mG = g;
    mH = h;
    mCost = mG + mH;
  }
  inline float GetG() { return mG; }
  inline int GetPathLink() const { return mParentLink; }
  inline void SetPathLink(int link) { mParentLink = link; }
  inline void SetBestPoint(const CVector3f& point) { mBestPoint = point; }
  inline const CVector3f& GetBestPoint() const { return mBestPoint; }
  inline void SetBestDistanceSquared(float distance) { mBestPointDistSq = distance; }
  inline float GetBestDistanceSquared() const { return mBestPointDistSq; }
  inline void SetCookie(int cookie) { mCookie = cookie; }
  inline int GetCookie() const { return mCookie; }

private:
  float mBestPointDistSq;
  CVector3f mBestPoint;
  int mCookie;
  float mCost;
  float mG;
  float mH;
  CPFRegionMP1* mParent;
  CPFRegionMP1* mOpenLess;
  CPFRegionMP1* mOpenMore;
  int mParentLink;
};
CHECK_SIZEOF(CPFRegionDataMP1, 0x40);

// One of a room's convex polygons to walk on, or the space above it to fly in.
class CPFRegionMP1 {
public:
  CPFRegionMP1();
  CPFRegionMP1(CPFAreaMP1& area, CInputStream& in);

  bool IsPointInside(const CVector3f& point) const;
  float PointHeight(const CVector3f& point) const;
  bool FindClosestPointOnPolygon(const rstl::vector< CVector3f >& polyPoints, const CVector3f& normal,
                                 const CVector3f& point, bool excludePolyPoints) const;
  bool FindBestPoint(rstl::vector< CVector3f >& polyPoints, const CVector3f& point, uint flags,
                     float paddingSq) const;
  void SetLinkTo(int index) const;
  void DropToGround(CVector3f& point) const;
  CVector3f GetLinkMidPoint(const CPFLinkMP1& link) const;
  CVector3f FitThroughLink2d(const CVector3f& source, const CPFLinkMP1& link,
                             const CVector3f& destination, float radius) const;
  CVector3f FitThroughLink3d(const CVector3f& source, const CPFLinkMP1& link, float height,
                             const CVector3f& destination, float radius, float halfHeight) const;

  inline void SetData(CPFRegionDataMP1* data) { mData = data; }
  inline CPFRegionDataMP1* Data() const { return mData; }
  inline int GetIndex() const { return mRegionIdx; }
  inline uint GetFlags() const { return mFlags; }
  inline int GetNumLinks() const { return mNumLinks; }
  inline const CPFLinkMP1* GetLink(int index) const { return &mStartLink[index]; }
  inline const CPFLinkMP1* GetPathLink() const { return &mStartLink[mData->GetPathLink()]; }
  inline const CVector3f& GetCentroid() const { return mCentroid; }
  inline void SetCentroid(const CVector3f& point) { mCentroid = point; }
  inline float GetHeight() const { return mHeight; }
  inline int GetNumNodes() const { return mNumNodes; }
  inline const CPFNodeMP1& GetNode(int index) const { return mStartNode[index]; }
  inline const CVector3f& GetNormal() const { return mNormal; }
  inline bool IsPointInsidePaddedAABox(const CVector3f& point, float padding) const {
    return point.GetX() >= mBounds.GetMinPoint().GetX() - padding &&
           point.GetX() <= mBounds.GetMaxPoint().GetX() + padding &&
           point.GetY() >= mBounds.GetMinPoint().GetY() - padding &&
           point.GetY() <= mBounds.GetMaxPoint().GetY() + padding &&
           point.GetZ() >= mBounds.GetMinPoint().GetZ() - padding &&
           point.GetZ() <= mBounds.GetMaxPoint().GetZ() + padding;
  }

private:
  int mNumNodes;
  const CPFNodeMP1* mStartNode;
  int mNumLinks;
  const CPFLinkMP1* mStartLink;
  uint mFlags; // who can go there: 1 walkers, 2 flyers, 4 swimmers; from bit 16 on, by the creature's index
  float mHeight;
  CVector3f mNormal;
  int mRegionIdx;
  CVector3f mCentroid;
  CAABox mBounds;
  CPFRegionDataMP1* mData;

  friend struct SPFRegionMP1Layout;
};
CHECK_SIZEOF(CPFRegionMP1, 0x68);

struct SPFRegionMP1Layout {
  CHECK_OFFSETOF(CPFRegionMP1, mFlags, 0x20);
  CHECK_OFFSETOF(CPFRegionMP1, mRegionIdx, 0x34);
  CHECK_OFFSETOF(CPFRegionMP1, mBounds, 0x44);
  CHECK_OFFSETOF(CPFRegionMP1, mData, 0x60);
};

// The GameCube game's X points the other way, and its Z is up. The names are guesses.
inline CVector3f ConvertFromMP1(const CVector3f& v) { return CVector3f(-v.GetX(), v.GetZ(), v.GetY()); }
inline CAABox ConvertFromMP1(const CAABox& box) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  return CAABox(CVector3f(-max.GetX(), min.GetZ(), min.GetY()), CVector3f(-min.GetX(), max.GetZ(), max.GetY()));
}
