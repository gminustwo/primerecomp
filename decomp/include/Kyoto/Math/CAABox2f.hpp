#pragma once

#include "Kyoto/Math/CVector2f.hpp"

class CAABox2f {
public:
  CAABox2f(const CVector2f& min, const CVector2f& max);
  CAABox2f(float minX, float minY, float maxX, float maxY);

  // Holds nothing until bounds are added.
  static CAABox2f BuildInvertedBox();

  void AccumulateBounds(const CVector2f& point);
  void AccumulateBounds(const CAABox2f& other);
  float GetWidth() const;
  float GetHeight() const;
  CVector2f GetCenter() const;
  bool Intersects(const CVector2f& point) const;
  bool Intersects(const CAABox2f& other) const;
  // A quarter of the box: bit 0 is the far half in X, bit 1 in Y.
  CAABox2f GetAABoxForCorner(int corner) const;
  bool Inside(const CAABox2f& other) const;

  const CVector2f& GetMinPoint() const { return mMin; }
  const CVector2f& GetMaxPoint() const { return mMax; }

private:
  CVector2f mMin;
  CVector2f mMax;
};
CHECK_SIZEOF(CAABox2f, 0x10);
