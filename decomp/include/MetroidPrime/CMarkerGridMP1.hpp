#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CSphere;

// A box of 16 cells each way with two bits for each.
class CMarkerGridMP1 {
public:
  explicit CMarkerGridMP1(const CAABox& bounds);

  uint GetValue(uint x, uint y, uint z) const;
  void SetValue(uint x, uint y, uint z, uint val);
  bool GetCoords(const CVector3f& point, uint& x, uint& y, uint& z) const;
  void Merge(const CMarkerGridMP1& other);
  bool AABoxTouchesData(const CAABox& box, uint val) const;
  void MarkCells(const CSphere& sphere, uint val);
  CVector3f GetWorldPositionForCell(uint x, uint y, uint z) const;

  inline const CAABox& GetBounds() const { return mBounds; }

private:
  CAABox mBounds;
  CVector3f mGridUnits;
  rstl::reserved_vector< uchar, 1024 > mGridState;
};
CHECK_SIZEOF(CMarkerGridMP1, 0x428);
