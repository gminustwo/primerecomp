#pragma once

#include "rstl/bit_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Numbers with 8 bits behind the point. The names of the functions are guesses.
class CVector3_Fixed8_8 {
public:
  inline CVector3_Fixed8_8() {}
  inline CVector3_Fixed8_8(short x, short y, short z) : mX(x), mY(y), mZ(z) {}
  inline CVector3_Fixed8_8(float x, float y, float z) : mX(ToFixed(x)), mY(ToFixed(y)), mZ(ToFixed(z)) {}

  static inline short ToFixed(float value) { return short(int(value * 256.f)); }

  short mX;
  short mY;
  short mZ;
};
CHECK_SIZEOF(CVector3_Fixed8_8, 6);

class CVector2_Fixed8_8 {
public:
  inline CVector2_Fixed8_8() : mX(0), mY(0) {}
  inline CVector2_Fixed8_8(short x, short y) : mX(x), mY(y) {}

  short mX;
  short mY;
  short x4_; // never set
};
CHECK_SIZEOF(CVector2_Fixed8_8, 6);

// One of the 8 x 8 columns of snow, rain or what floats in water around the player. The names of the fields are guesses.
class CEnvFxManagerGrid {
public:
  inline CEnvFxManagerGrid() : mDensity(1.f) {}
  CEnvFxManagerGrid(const CVector2_Fixed8_8& position, const CVector2_Fixed8_8& extent, int capacity);
  inline ~CEnvFxManagerGrid() {} // so they are copied, never moved

  inline bool Contains(int x, int z) const {
    return mPosition.mX <= x && x < short(mPosition.mX + mExtent.mX) && mPosition.mY <= z &&
           z < short(mPosition.mY + mExtent.mY);
  }
  inline float GetCenterX() const { return float(short(mPosition.mX + mExtent.mX / 2)) * 0.00390625f; }
  inline float GetCenterZ() const { return float(short(mPosition.mY + mExtent.mY / 2)) * 0.00390625f; }

  CVector2_Fixed8_8 mPosition; // x and z
  CVector2_Fixed8_8 mExtent;
  rstl::vector< CVector3_Fixed8_8 > mParticles;
  rstl::vector< uchar > mVariants; // which layer of the texture each one shows
  float mDensity;
};
CHECK_SIZEOF(CEnvFxManagerGrid, 0x38);

// Which of them are open to the sky, and down to where.
class CEnvFxManagerGridVisibility {
public:
  CEnvFxManagerGridVisibility();

  void Initialize(int count);

  rstl::bit_vector< rstl::vector< uint > > mVisible;
  rstl::vector< float > mHeights;
};
CHECK_SIZEOF(CEnvFxManagerGridVisibility, 0x28);

namespace NEnvFxManager {
void copy_grid_cells(rstl::vector< CEnvFxManagerGrid >& to, const rstl::vector< CEnvFxManagerGrid >& from);
}

// How far the snow falls and drifts, one step after the other.
namespace NEnvFxSnowForces {
const float* get_forces_data(); // x and z of each
int get_forces_count();
} // namespace NEnvFxSnowForces
