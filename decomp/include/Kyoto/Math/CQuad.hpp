#pragma once

#include "Kyoto/Math/CPlane.hpp"

class CLineSeg;
class CTri;

// A corner while CQuad::GetState sorts them by distance from the first one.
class CQuadPntInfo {
public:
  inline CQuadPntInfo(const CVector3f& point, int index, float distanceSquared)
  : mPoint(&point), mIndex(index), mDistanceSquared(distanceSquared) {}

  static int Compare(const void* a, const void* b);

  float GetDistanceSquared() const { return mDistanceSquared; }

private:
  const CVector3f* mPoint;
  int mIndex;
  float mDistanceSquared;
};
CHECK_SIZEOF(CQuadPntInfo, 0x10);

class CQuad {
public:
  // Names are guesses.
  enum EEdgeId {
    kEI_Invalid = -1,
    kEI_Edge01,
    kEI_Edge12,
    kEI_Edge23,
    kEI_Edge30,
    kEI_Diagonal02,
    kEI_Diagonal13,
    kEI_None,
  };

  CQuad(const CVector3f& a, const CVector3f& b, const CVector3f& c, const CVector3f& d);

  CLineSeg GetEdge(EEdgeId edge) const;
  // The triangle that starts with the edge.
  CTri GetTriangle(EEdgeId edge) const;
  EEdgeId GetSharedEdge(const CQuad& other) const;
  int GetSharedPoint(const CQuad& other) const;
  int GetState() const;

  const CPlane& GetPlane() const { return mPlane; }
  const CVector3f& GetPoint(int point) const { return mPoints[point]; }

private:
  CPlane mPlane;
  CVector3f mPoints[4];
};
CHECK_SIZEOF(CQuad, 0x40);
