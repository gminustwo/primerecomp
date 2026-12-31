#include "Kyoto/Math/CSimultaneousSolver3f.hpp"

#include "Kyoto/Math/CPlane.hpp"
#include "rstl/algorithm.hpp"

static inline bool is_zero(double v) { return __builtin_fabs(v) < 1e-9; }

CSimultaneousSolver3f::CSimultaneousSolver3f(float a0, float b0, float c0, float d0, float a1, float b1, float c1,
                                             float d1, float a2, float b2, float c2, float d2)
: m{{a0, b0, c0, d0}, {a1, b1, c1, d1}, {a2, b2, c2, d2}}, mSolved(false), mSolution(0.f, 0.f, 0.f) {
  Solve();
}

CSimultaneousSolver3f::CSimultaneousSolver3f(const CVector3f& row0, float d0, const CVector3f& row1, float d1,
                                             const CVector3f& row2, float d2)
: m{{row0.GetX(), row0.GetY(), row0.GetZ(), d0},
    {row1.GetX(), row1.GetY(), row1.GetZ(), d1},
    {row2.GetX(), row2.GetY(), row2.GetZ(), d2}}
, mSolved(false)
, mSolution(0.f, 0.f, 0.f) {
  Solve();
}

// The game's own mistake, kept: it takes the normals' x for y and z too.
CSimultaneousSolver3f::CSimultaneousSolver3f(const CPlane& a, const CPlane& b, const CPlane& c)
: m{{a.GetNormal().GetX(), a.GetNormal().GetX(), a.GetNormal().GetX(), a.GetConstant()},
    {b.GetNormal().GetX(), b.GetNormal().GetX(), b.GetNormal().GetX(), b.GetConstant()},
    {c.GetNormal().GetX(), c.GetNormal().GetX(), c.GetNormal().GetX(), c.GetConstant()}}
, mSolved(false)
, mSolution(0.f, 0.f, 0.f) {
  Solve();
}

void CSimultaneousSolver3f::Solve() {
  if (is_zero(m[0][0])) {
    if (!is_zero(m[2][0])) {
      SwapRows(0, 2);
    } else if (!is_zero(m[1][0])) {
      SwapRows(0, 1);
    }
  }
  if (is_zero(m[1][0]) && !is_zero(m[2][0])) {
    SwapRows(1, 2);
  }
  GaussianElimination();
  if (!is_zero(m[0][0]) && !is_zero(m[1][1]) && !is_zero(m[2][2])) {
    const double z = m[2][3] / m[2][2];
    const double y = (m[1][3] - z * m[1][2]) / m[1][1];
    const double x = (m[0][3] - (z * m[0][2] + m[0][1] * y)) / m[0][0];
    mSolution = CVector3f(float(x), float(y), float(z));
    mSolved = true;
  }
}

void CSimultaneousSolver3f::SwapRows(int a, int b) {
  for (int i = 0; i < 4; ++i) {
    rstl::swap(m[a][i], m[b][i]);
  }
}

void CSimultaneousSolver3f::GaussianElimination() {
  if (!is_zero(m[1][0])) {
    ReduceRow(0, 1, 0);
  }
  if (!is_zero(m[2][0])) {
    ReduceRow(0, 2, 0);
  }
  if (!is_zero(m[2][1])) {
    ReduceRow(1, 2, 1);
  }
}

// Swaps them if the other has nothing in that column.
void CSimultaneousSolver3f::ReduceRow(int by, int row, int column) {
  if (is_zero(m[by][column])) {
    SwapRows(by, row);
    return;
  }
  const double scale = m[row][column] / m[by][column];
  for (int i = 0; i < 4; ++i) {
    m[row][i] -= scale * m[by][i];
  }
  m[row][column] = 0.0;
}
