#pragma once

#include "Kyoto/Math/CVector3i.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

class CAABox3i {
public:
  enum EBoxEdgeId {
    kBE_Edge0, kBE_Edge1, kBE_Edge2, kBE_Edge3, kBE_Edge4, kBE_Edge5,
    kBE_Edge6, kBE_Edge7, kBE_Edge8, kBE_Edge9, kBE_Edge10, kBE_Edge11,
  };
  // Name is a guess. Corners are numbered as in GetPoint.
  struct SEdgeVertices {
    inline SEdgeVertices(int start, int end) : mStart(start), mEnd(end) {}

    int mStart;
    int mEnd;
  };

  CAABox3i(const CVector3i& min, const CVector3i& max);
  CAABox3i(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static SEdgeVertices GetEdgeVertexIndices(int edge);
  static SEdgeVertices GetEdgeVertexIndices(EBoxEdgeId edge);

  bool DoBoundsOverlap(const CAABox3i& other) const;
  void AccumulateBounds(const CVector3i& point);
  bool Inside(const CAABox3i& other) const;
  CVector3i ClampToBox(const CVector3i& point) const;
  CAABox3i GetBooleanIntersection(const CAABox3i& other) const; // 0 along axes that don't meet
  bool Invalid() const; // inside out on every axis, or all zero
  int GetVolume() const;
  CVector3i GetCenterPoint() const;
  CVector3i GetPoint(int point) const;
  bool PointInside(const CVector3i& point) const;

  inline const CVector3i& GetMinPoint() const { return mMin; }
  inline const CVector3i& GetMaxPoint() const { return mMax; }

  static const CAABox3i skNullBox; // from zero to zero

private:
  CAABox3i() = default;

  CVector3i mMin;
  CVector3i mMax;
};
CHECK_SIZEOF(CAABox3i, 0x18);
