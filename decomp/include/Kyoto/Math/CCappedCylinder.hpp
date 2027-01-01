#pragma once

#include "Kyoto/Math/CUnitVector3f.hpp"

class CAABox;
class COBBox;
class CTransform4f;

// A cylinder with flat ends.
class CCappedCylinder {
public:
  CCappedCylinder(const CVector3f& center, const CUnitVector3f& axis, float length, float radius);
  CCappedCylinder(CInputStream& in);
  void PutTo(COutputStream& out) const;

  static CCappedCylinder FromEndPoints(const CVector3f& a, const CVector3f& b, float radius);

  CCappedCylinder GetTransformedCylinder(const CTransform4f& xf) const;
  bool PointInside(const CVector3f& point) const;
  CAABox CalculateAABox() const;
  COBBox CalculateOBBox() const;
  // A point inside stays where it is.
  CVector3f ClampToSurface(const CVector3f& point) const;

  const CVector3f& GetCenter() const { return mCenter; }
  const CUnitVector3f& GetAxis() const { return mAxis; }
  float GetLength() const { return mHalfLength * 2.f; }
  float GetHalfLength() const { return mHalfLength; } // name is a guess
  float GetRadius() const { return mRadius; }
  // The names of these are guesses.
  inline void SetLength(float length) { mHalfLength = length * 0.5f; }
  inline void SetRadius(float radius) { mRadius = radius; }

private:
  CVector3f mCenter;
  CUnitVector3f mAxis;
  float mHalfLength;
  float mRadius;
};
CHECK_SIZEOF(CCappedCylinder, 0x20);
