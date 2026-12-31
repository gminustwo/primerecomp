#pragma once

#include "Kyoto/Math/CVector2i.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A rectangle of pixels, such as a viewport.
class CAABox2i {
public:
  CAABox2i(const CVector2i& min, const CVector2i& max);
  CAABox2i(int minX, int minY, int maxX, int maxY);
  CAABox2i(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static CAABox2i BuildInvertedBox(); // holds nothing, so AccumulateBounds can start from it
  static CAABox2i GetBooleanIntersection(const CAABox2i& a, const CAABox2i& b);

  void AccumulateBounds(const CVector2i& point);
  void AccumulateBounds(const CAABox2i& other);
  int GetWidth() const;
  int GetHeight() const;
  CVector2i GetCenterPoint() const;
  bool Intersects(const CVector2i& point) const; // the far edges are outside
  bool Intersects(const CAABox2i& other) const;
  bool Inside(const CAABox2i& other) const;
  bool Invalid() const;
  CAABox2i MakePaddedAABox(const CVector2i& padding) const;

  inline const CVector2i& GetMinPoint() const { return mMin; }
  inline const CVector2i& GetMaxPoint() const { return mMax; }

private:
  CVector2i mMin;
  CVector2i mMax;
};
CHECK_SIZEOF(CAABox2i, 0x10);
