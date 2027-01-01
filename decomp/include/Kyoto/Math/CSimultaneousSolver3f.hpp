#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CPlane;

// Solves three equations with three unknowns: a * x + b * y + c * z = d. Where three planes meet, for one.
class CSimultaneousSolver3f {
public:
  CSimultaneousSolver3f(float a0, float b0, float c0, float d0, float a1, float b1, float c1, float d1, float a2,
                        float b2, float c2, float d2);
  CSimultaneousSolver3f(const CVector3f& row0, float d0, const CVector3f& row1, float d1, const CVector3f& row2,
                        float d2);
  CSimultaneousSolver3f(const CPlane& a, const CPlane& b, const CPlane& c);

  inline bool IsSolved() const { return mSolved; }
  inline const CVector3f& GetSolution() const { return mSolution; }

private:
  void Solve();
  void SwapRows(int a, int b);
  void GaussianElimination();
  void ReduceRow(int by, int row, int column);

  double m[3][4];
  bool mSolved;
  CVector3f mSolution;
};
CHECK_SIZEOF(CSimultaneousSolver3f, 0x70);
