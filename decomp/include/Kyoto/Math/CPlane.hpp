#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"

// The points p with Dot(p, normal) == constant.
class CPlane {
public:
  inline CPlane(const CUnitVector3f& normal, float constant)
  : mNormal(normal), mConstant(constant) {}
  CPlane(const CVector3f& a, const CVector3f& b, const CVector3f& c);
  CPlane(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CPlane CreateXYPlane();
  static CPlane CreateXZPlane();
  static CPlane CreateYZPlane();

  CPlane AsTranslatedAlongNormal(float distance) const;
  CPlane AsNegated() const;
  // Distance along dir from origin to the plane, 0 when they are parallel.
  float ClipLine(const CVector3f& origin, const CUnitVector3f& dir) const;
  // Fraction of the way from start to end, 1 when the segment is parallel to the plane.
  float ClipLineSegment(const CVector3f& start, const CVector3f& end) const;
  CVector3f ClipLineSegmentVector(const CVector3f& start, const CVector3f& end) const;
  CVector3f GetClosestPoint(const CVector3f& point) const;
  CVector3f ProjectVectorOntoPlane(const CVector3f& v) const;

  const CUnitVector3f& GetNormal() const { return mNormal; }
  float GetConstant() const { return mConstant; }
  inline float GetHeight(const CVector3f& point) const {
    return CVector3f::Dot(point, mNormal) - mConstant;
  }

private:
  CUnitVector3f mNormal;
  float mConstant;
};
CHECK_SIZEOF(CPlane, 0x10);

bool close_enough(const CPlane& a, const CPlane& b, float epsilon);
