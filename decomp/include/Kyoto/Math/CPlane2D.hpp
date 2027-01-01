#pragma once

#include "Kyoto/Math/CVector2f.hpp"

// A line in two dimensions: the points p with Dot(p, normal) == constant.
class CPlane2D {
public:
  CPlane2D(const CVector2f& normal, float constant);
  CPlane2D(const CVector2f& normal, const CVector2f& point);

  float GetHeight(const CVector2f& point) const;
  CVector2f GetClosestPoint(const CVector2f& point) const;

  static bool CalculatePlaneToPlaneIntersection(const CPlane2D& a, const CPlane2D& b,
                                                CVector2f& point);
  // How many points there are: 0, 1 (the plane touches the circle; both are set) or 2.
  static int CalculatePlaneToCircleIntersection(const CPlane2D& plane, const CVector2f& center,
                                                float radius, CVector2f& first, CVector2f& second);

  const CVector2f& GetNormal() const { return mNormal; }
  float GetConstant() const { return mConstant; }
  // The game inlines it; the name is a guess.
  inline void Set(const CVector2f& normal, float constant) {
    mNormal = normal;
    mConstant = constant;
  }

private:
  CVector2f mNormal;
  float mConstant;
};
CHECK_SIZEOF(CPlane2D, 0xc);

bool close_enough(const CPlane2D& a, const CPlane2D& b, float epsilon);
