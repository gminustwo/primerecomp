#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The numbers alone, wherever they are.
template < typename T, uchar N, typename Storage >
class CSHProbeBase : public Storage {};

namespace NSphericalHarmonics {
template < typename T, uchar N, typename Storage >
void lerp(const CSHProbeBase< T, N, Storage >& a, const CSHProbeBase< T, N, Storage >& b, float t,
          CSHProbeBase< T, N, Storage >& out) {
  for (int i = 0; i < N; ++i) {
    out[i] = a[i] + (b[i] - a[i]) * t;
  }
}
} // namespace NSphericalHarmonics

// Light from all directions as spherical harmonics: 4 or 9 numbers, each a color.
template < typename T, uchar N >
class CSHProbe : public CSHProbeBase< T, N, rstl::reserved_vector< T, N > > {
public:
  inline CSHProbe() { this->resize(N, CVector3f::skZeroVector); }

  // Adds a light from a direction.
  void Project(const CVector3f& direction, const T& color);
  T Evaluate(const CVector3f& direction) const;
};

template < typename T, uchar N >
T CSHProbe< T, N >::Evaluate(const CVector3f& direction) const {
  const float x = direction.GetX();
  const float y = direction.GetY();
  const float z = direction.GetZ();
  T out = CVector3f::skZeroVector;
  out += (*this)[0];
  out += (*this)[1] * y;
  out += (*this)[2] * z;
  out += (*this)[3] * x;
  if constexpr (N > 4) {
    out += (*this)[4] * x * y;
    out += (*this)[5] * y * z;
    out += (*this)[6] * (3.0f * z * z - 1.0f);
    out += (*this)[7] * x * z;
    out += (*this)[8] * (x * x - y * y);
  }
  return out;
}

template <>
void CSHProbe< CVector3f, 4 >::Project(const CVector3f& direction, const CVector3f& color);

// The factors are the harmonics' own times 16/17 pi: a light straight ahead comes out at its full
// strength.
template <>
inline void CSHProbe< CVector3f, 9 >::Project(const CVector3f& direction, const CVector3f& color) {
  static constexpr float kBand0 = 0.8340959f;
  static constexpr float kBand1 = 1.4446964f;
  static constexpr float kBand2 = 3.2304394f;
  static constexpr float kBand2Z = 0.9325476f;
  static constexpr float kBand2XY = 1.6152197f;
  const float x = direction.GetX();
  const float y = direction.GetY();
  const float z = direction.GetZ();
  (*this)[0] += kBand0 * color;
  (*this)[1] += y * kBand1 * color;
  (*this)[2] += z * kBand1 * color;
  (*this)[3] += x * kBand1 * color;
  (*this)[4] += x * y * kBand2 * color;
  (*this)[5] += y * z * kBand2 * color;
  (*this)[6] += (z * z * 3.0f - 1.0f) * kBand2Z * color;
  (*this)[7] += x * z * kBand2 * color;
  (*this)[8] += (x * x - y * y) * kBand2XY * color;
}
static_assert(sizeof(CSHProbe< CVector3f, 9 >) == 0x70, "CSHProbe has the wrong size");
