#include "Kyoto/Math/CSimultaneousSolver2f.hpp"

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/algorithm.hpp"

static inline bool is_zero(double v) { return __builtin_fabs(v) < 1e-9; }

CSimultaneousSolver2f::CSimultaneousSolver2f(float a0, float b0, float c0, float a1, float b1, float c1)
: mSolved(false), mX(0.f), mY(0.f) {
  m[0][0] = a0;
  m[0][1] = b0;
  m[0][2] = c0;
  m[1][0] = a1;
  m[1][1] = b1;
  m[1][2] = c1;
  Solve();
}

CSimultaneousSolver2f::CSimultaneousSolver2f(const CVector2f& row0, float c0, const CVector2f& row1, float c1)
: mSolved(false), mX(0.f), mY(0.f) {
  m[0][0] = row0.GetX();
  m[0][1] = row0.GetY();
  m[0][2] = c0;
  m[1][0] = row1.GetX();
  m[1][1] = row1.GetY();
  m[1][2] = c1;
  Solve();
}

CSimultaneousSolver2f::CSimultaneousSolver2f(const CVector3f& row0, const CVector3f& row1)
: mSolved(false), mX(0.f), mY(0.f) {
  m[0][0] = row0.GetX();
  m[0][1] = row0.GetY();
  m[0][2] = row0.GetZ();
  m[1][0] = row1.GetX();
  m[1][1] = row1.GetY();
  m[1][2] = row1.GetZ();
  Solve();
}

void CSimultaneousSolver2f::Solve() {
  if (is_zero(m[0][0]) && !is_zero(m[1][0])) {
    SwapRows();
  }
  GaussianElimination();
  if (!is_zero(m[0][0]) && !is_zero(m[1][1])) {
    const double y = m[1][2] / m[1][1];
    mX = float((m[0][2] - y * m[0][1]) / m[0][0]);
    mY = float(y);
    mSolved = true;
  }
}

void CSimultaneousSolver2f::SwapRows() {
  for (int i = 0; i < 3; ++i) {
    rstl::swap(m[0][i], m[1][i]);
  }
}

void CSimultaneousSolver2f::GaussianElimination() {
  if (!is_zero(m[0][0]) && !is_zero(m[1][0])) {
    const double scale = m[1][0] / m[0][0];
    m[1][0] = 0.0;
    m[1][1] -= scale * m[0][1];
    m[1][2] -= scale * m[0][2];
  }
}
