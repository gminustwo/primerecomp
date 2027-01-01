#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/PathFinding/CPFAreaManager.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CPFArea;
class CPFRegion;
class CVector2f;

// A point of a way, in its area's space.
class CPathPoint {
public:
  // How to get to it from the one before. The values' names are guesses.
  enum EType { kPT_Walk, kPT_Jump, kPT_Obstruction, kPT_StepUp, kPT_LongJump };

  inline CPathPoint(CPFAreaManager* areas, int area, const CVector3f& point, int edge, int region, EType type,
                    int linkArea, int link, float cost)
  : mAreas(areas)
  , mArea(area)
  , mPoint(point)
  , mEdge(edge)
  , mRegion(region)
  , mType(type)
  , mLinkArea(linkArea)
  , mLink(link)
  , mCost(cost)
  , mForced(false) {}

  const CPFRegion* GetRegion() const; // null when there is none
  CPFRegion* Region() const;
  CVector3f GetPointWR() const; // in the room's space
  void SetPointWR(const CVector3f& point);
  rstl::optional_object< CVector3f > GetEdgePoint1WR() const;
  rstl::optional_object< CVector3f > GetEdgePoint2WR() const;

  // The names are guesses.
  inline int GetArea() const { return mArea; }
  inline const CVector3f& GetPoint() const { return mPoint; }
  inline CVector3f& Point() { return mPoint; }
  inline void SetPoint(const CVector3f& point) { mPoint = point; }
  inline void SetEdgePoints(const CVector3f& a, const CVector3f& b) {
    mEdgePoint1 = a;
    mEdgePoint2 = b;
  }
  inline int GetEdge() const { return mEdge; }
  inline void SetEdge(int edge) { mEdge = edge; }
  inline int GetRegionIndex() const { return mRegion; }
  inline EType GetType() const { return mType; }
  inline bool IsJump() const { return mType == kPT_Jump || mType == kPT_LongJump; }
  inline int GetLinkArea() const { return mLinkArea; }
  inline int GetLink() const { return mLink; }
  inline void SetLink(int area, int link) {
    mLinkArea = area;
    mLink = link;
  }
  inline void SetType(EType type) { mType = type; }
  inline float GetCost() const { return mCost; }
  inline void SetCost(float cost) { mCost = cost; }
  inline bool IsForced() const { return mForced; }
  inline void SetForced(bool forced) { mForced = forced; }

private:
  CPFAreaManager* mAreas;
  int mArea;
  CVector3f mPoint;
  rstl::optional_object< CVector3f > mEdgePoint1; // the ends of what it crosses
  rstl::optional_object< CVector3f > mEdgePoint2;
  int mEdge; // of those the way was built from; -1 for none
  int mRegion;
  EType mType;
  int mLinkArea; // the area it leads to
  int mLink;     // the id of the link to another area it is on
  float mCost;   // of the way up to here
  bool mForced;  // stays, even if the way would be straight without it
};
CHECK_SIZEOF(CPathPoint, 0x58);

// What a way crosses: a link between two regions, seen in its direction.
class CPathEdge {
public:
  inline CPathEdge(const CPathPoint& left, const CPathPoint& right, int index, bool forced)
  : mLeft(left), mRight(right), mIndex(index), mForced(forced) {
    mLeft.SetEdge(index);
    mRight.SetEdge(index);
  }

  CVector3f CalculateClosestPoint(const CVector3f& from, const CVector3f& to) const; // to the line between the two

  // The names are guesses.
  inline const CPathPoint& GetLeft() const { return mLeft; }
  inline const CPathPoint& GetRight() const { return mRight; }
  inline bool IsForced() const { return mForced; }

private:
  CPathPoint mLeft;
  CPathPoint mRight;
  int mIndex;
  bool mForced;
};
CHECK_SIZEOF(CPathEdge, 0xb8);
