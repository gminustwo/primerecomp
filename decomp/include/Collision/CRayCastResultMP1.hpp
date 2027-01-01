#pragma once

#include "Collision/CMaterialListMP1.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

// What a ray hits first, as in the GameCube game.
class CRayCastResultMP1 {
public:
  inline CRayCastResultMP1()
  : mTime(0.f)
  , mPoint(0.f, 0.f, 0.f)
  , mPlane(static_cast< const CUnitVector3f& >(CVector3f::skRightVector), 0.f)
  , mValid(false) {}
  inline CRayCastResultMP1(float time, const CVector3f& point, const CPlane& plane,
                           const CMaterialListMP1& material)
  : mTime(time), mPoint(point), mPlane(plane), mValid(true), mMaterial(material) {}

  inline bool IsValid() const { return mValid; }
  inline float GetTime() const { return mTime; }
  inline const CVector3f& GetPoint() const { return mPoint; }
  inline const CPlane& GetPlane() const { return mPlane; }
  inline const CMaterialListMP1& GetMaterial() const { return mMaterial; }

private:
  float mTime;
  CVector3f mPoint;
  CPlane mPlane;
  bool mValid;
  CMaterialListMP1 mMaterial;
};
CHECK_SIZEOF(CRayCastResultMP1, 0x30);
