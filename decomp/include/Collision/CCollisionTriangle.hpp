#pragma once

#include "Collision/CCollisionMaterial.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

// A triangle out of a collision tree, with its material. All of it is inlined: only the class's name is the game's.
class CCollisionTriangle {
public:
  inline CCollisionTriangle(const CVector3f& a, const CVector3f& b, const CVector3f& c,
                            const CCollisionMaterial& material)
  : mPoints{a, b, c}, mMaterial(material) {}

  inline const CVector3f& GetPointA() const { return mPoints[0]; }
  inline const CVector3f& GetPointB() const { return mPoints[1]; }
  inline const CVector3f& GetPointC() const { return mPoints[2]; }
  inline const CVector3f& GetPoint(int i) const { return mPoints[i]; }
  inline const CCollisionMaterial& GetMaterial() const { return mMaterial; }
  inline CUnitVector3f GetNormal() const {
    const CVector3f normal = CVector3f::Cross(mPoints[1] - mPoints[0], mPoints[2] - mPoints[0]).AsNormalized();
    return CUnitVector3f(normal.GetX(), normal.GetY(), normal.GetZ());
  }

private:
  CVector3f mPoints[3];
  CCollisionMaterial mMaterial;
};
CHECK_SIZEOF(CCollisionTriangle, 0x38);
