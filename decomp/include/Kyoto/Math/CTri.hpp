#pragma once

#include "Kyoto/Math/CPlane.hpp"

class CTri {
public:
  inline CTri(const CVector3f& a, const CVector3f& b, const CVector3f& c)
  : mPlane(a, b, c), mPointA(a), mPointB(b), mPointC(c) {}

  const CPlane& GetPlane() const { return mPlane; }
  const CVector3f& GetPointA() const { return mPointA; }
  const CVector3f& GetPointB() const { return mPointB; }
  const CVector3f& GetPointC() const { return mPointC; }

private:
  CPlane mPlane;
  CVector3f mPointA;
  CVector3f mPointB;
  CVector3f mPointC;
};
CHECK_SIZEOF(CTri, 0x34);
