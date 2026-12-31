#pragma once

#include "types.h"

class CVector2f;
class CVector3f;

// Solves two equations with two unknowns: a * x + b * y = c.
class CSimultaneousSolver2f {
public:
  CSimultaneousSolver2f(float a0, float b0, float c0, float a1, float b1, float c1);
  CSimultaneousSolver2f(const CVector2f& row0, float c0, const CVector2f& row1, float c1);
  CSimultaneousSolver2f(const CVector3f& row0, const CVector3f& row1);

  inline bool IsSolved() const { return mSolved; }
  inline float GetX() const { return mX; }
  inline float GetY() const { return mY; }

private:
  void Solve();
  void SwapRows();
  void GaussianElimination();

  double m[2][3];
  bool mSolved;
  float mX;
  float mY;
};
CHECK_SIZEOF(CSimultaneousSolver2f, 0x40);
