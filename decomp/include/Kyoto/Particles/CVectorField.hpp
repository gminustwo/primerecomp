#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector3i.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

// A grid of vectors that goes on without end in all directions.
class CVectorField {
public:
  explicit CVectorField(CInputStream& in);
  void PutTo(COutputStream& out) const;

  // The vector at a place, between those of the eight corners around it.
  void ComputeFieldVector(const CVector3f& position, CVector3f& out) const;

private:
  void GetCellData(const CVector3f& position, CVector3i& cell, CVector3f& fraction) const;

  CVector3i mSize;
  CVector3f mCellsPerUnit;
  int mRowStep; // from one Y to the next
  CAABox mBounds;
  rstl::vector< CVector3f > mVectors;
};
CHECK_SIZEOF(CVectorField, 0x48);
