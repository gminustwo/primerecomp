#include "Kyoto/Particles/CParticleMath.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/SinCos.hpp"
#include "Kyoto/Particles/CParticleValues.hpp"

static const uint skNoiseSize = 256;

CTransform4f CParticleMath::CreateTransformFromEulerAnglesDeg_ZYX(const CVector3f& angles) {
  const float yaw = angles.GetY() * 0.017453292f;
  const float roll = angles.GetZ() * 0.017453292f;
  SSinCos x(angles.GetX() * 0.017453292f);
  SSinCos y(yaw);
  SSinCos z(roll);
  x.Normalize();
  y.Normalize();
  z.Normalize();
  const float sxsy = x.mSin * y.mSin;
  const float cxsy = x.mCos * y.mSin;
  return CTransform4f(y.mCos * z.mCos, sxsy * z.mCos - x.mCos * z.mSin,
                      cxsy * z.mCos + x.mSin * z.mSin, 0.f, //
                      y.mCos * z.mSin, sxsy * z.mSin + x.mCos * z.mCos,
                      cxsy * z.mSin - x.mSin * z.mCos, 0.f, //
                      -y.mSin, x.mSin * y.mCos, x.mCos * y.mCos, 0.f);
}

static inline CUnitVector3f MakeAxis(float x, float y, float z) {
  CUnitVector3f axis(x, y, z);
  axis.Normalize();
  return axis;
}

CQuaternion CParticleMath::CreateQuaternionFromEulerAnglesDeg_XYZ(const CVector3f& angles) {
  static const CUnitVector3f skAxisX = MakeAxis(1.f, 0.f, 0.f);
  static const CUnitVector3f skAxisY = MakeAxis(0.f, 1.f, 0.f);
  static const CUnitVector3f skAxisZ = MakeAxis(0.f, 0.f, 1.f);
  CQuaternion result = CQuaternion::sNoRotation;
  if (angles.GetX() != 0.f) {
    result = CQuaternion::Multiply(
        result, CQuaternion::AxisAngle(skAxisX, CRelAngle::FromDegrees(angles.GetX())));
  }
  if (angles.GetY() != 0.f) {
    result = CQuaternion::Multiply(
        result, CQuaternion::AxisAngle(skAxisY, CRelAngle::FromDegrees(angles.GetY())));
  }
  if (angles.GetZ() != 0.f) {
    result = CQuaternion::Multiply(
        result, CQuaternion::AxisAngle(skAxisZ, CRelAngle::FromDegrees(angles.GetZ())));
  }
  return result;
}

CColor4i CParticleMath::ColorModulate(const CColor4i& a, const CColor4i& b) {
  return CColor4i(uchar(a.GetRed() * b.GetRed() / 255u), uchar(a.GetGreen() * b.GetGreen() / 255u),
                  uchar(a.GetBlue() * b.GetBlue() / 255u),
                  uchar(a.GetAlpha() * b.GetAlpha() / 255u));
}

static inline uchar Modulate2x(uchar a, uchar b) {
  const float v = float(a * b) * (2.f / 255.f);
  return uchar(int(CMath::FastFSel(1.f - v, v, 1.f)));
}

// The game's own mistake: nothing gets brighter than 1 of 255.
CColor4i CParticleMath::ColorModulate2x(const CColor4i& a, const CColor4i& b) {
  return CColor4i(Modulate2x(a.GetRed(), b.GetRed()), Modulate2x(a.GetGreen(), b.GetGreen()),
                  Modulate2x(a.GetBlue(), b.GetBlue()), Modulate2x(a.GetAlpha(), b.GetAlpha()));
}

CColor4f16 CParticleMath::ColorModulate2x(const CColor4f16& a, const CColor4f16& b) {
  const float r = a.GetRed() * b.GetRed();
  const float g = a.GetGreen() * b.GetGreen();
  const float blue = a.GetBlue() * b.GetBlue();
  const float alpha = a.GetAlpha() * b.GetAlpha();
  return CColor4f16(r + r, g + g, blue + blue, alpha + alpha);
}

// Two channels at once.
CColor4i CParticleMath::ColorLerp(const CColor4i& a, const CColor4i& b, float t) {
  const int factor = int(t * 256.f);
  const uint from = __builtin_bit_cast(uint, a);
  const uint to = __builtin_bit_cast(uint, b);
  const uint fromRB = from & 0xff00ff;
  const uint fromGA = from >> 8 & 0xff00ff;
  const uint rb = fromRB + (((to & 0xff00ff) - fromRB) * factor >> 8);
  const uint ga = ((to >> 8 & 0xff00ff) - fromGA) * factor + (fromGA << 8);
  return __builtin_bit_cast(CColor4i, (rb & 0xff00ff) | (ga & 0xff00ff00));
}

bool CParticleMath::CrossIntoMatrixRow(CMatrix3f* matrix, int row1, int row2, int toRow) {
  float* const rows = reinterpret_cast< float* >(matrix);
  const float* const a = &rows[row1];
  const float* const b = &rows[row2];
  const float x = a[1] * b[2] - a[2] * b[1];
  const float y = a[2] * b[0] - a[0] * b[2];
  const float z = a[0] * b[1] - a[1] * b[0];
  const float squared = z * z + (x * x + y * y);
  if (squared < CParticleValues::skMinNormalizableMagSqd) {
    return false;
  }
  const float scale = CMath::InvSqrtF(squared);
  float* const to = &rows[toRow];
  to[0] = x * scale;
  to[1] = y * scale;
  to[2] = z * scale;
  return true;
}

template < typename TNoise >
static inline float AddOctaves(float scale, int octaves, float persistence, const TNoise& noise) {
  float sum = 0.f;
  float strength = 1.f;
  for (int i = 0; i < octaves; ++i) {
    sum += strength * noise(scale);
    strength *= persistence;
    scale += scale;
  }
  return sum;
}

float CParticleMath::PerlinNoiseOctave3d(float x, float y, float z, float scale, int octaves,
                                         float persistence) {
  return AddOctaves(scale, octaves, persistence, [&](float s) {
    return CMath::Noise3d(s * x, s * y, s * z, skNoiseSize);
  });
}

float CParticleMath::PerlinNoiseOctave2dSliceXY(float x, float y, float scale, int octaves,
                                                float persistence) {
  return AddOctaves(scale, octaves, persistence,
                    [&](float s) { return CMath::Noise3d(s * x, s * y, 0.f, skNoiseSize); });
}

float CParticleMath::PerlinNoiseOctave2dSliceXZ(float x, float z, float scale, int octaves,
                                                float persistence) {
  return AddOctaves(scale, octaves, persistence,
                    [&](float s) { return CMath::Noise3d(s * x, 0.f, s * z, skNoiseSize); });
}

float CParticleMath::PerlinNoiseOctave2dSliceYZ(float y, float z, float scale, int octaves,
                                                float persistence) {
  return AddOctaves(scale, octaves, persistence,
                    [&](float s) { return CMath::Noise3d(0.f, s * y, s * z, skNoiseSize); });
}

CVector3f CParticleMath::CurlNoise_PerlinOctave3d(float x, float y, float z, float scale,
                                                  int octaves, float persistence, float step) {
  const float inverse = 1.f / (step + step);
  const auto noise = [&](float px, float py, float pz) __attribute__((always_inline)) {
    return AddOctaves(scale, octaves, persistence, [&](float s) {
      return CMath::Noise3d(px * s, py * s, pz * s, skNoiseSize);
    });
  };
  const float dx = inverse * (noise(x + step, y, z) - noise(x - step, y, z));
  const float dy = inverse * (noise(x, y + step, z) - noise(x, y - step, z));
  const float dz = inverse * (noise(x, y, z + step) - noise(x, y, z - step));
  return CVector3f(dy - dz, dz - dx, dx - dy);
}

CVector2f CParticleMath::CurlNoise_PerlinOctave2dSliceXY(float x, float y, float scale,
                                                         int octaves, float persistence,
                                                         float step) {
  const auto noise = [&](float px, float py) __attribute__((always_inline)) {
    return AddOctaves(scale, octaves, persistence, [&](float s) {
      return CMath::Noise3d(px * s, py * s, 0.f, skNoiseSize);
    });
  };
  const float inverse = 1.f / (step + step);
  const float dx = noise(x + step, y) - noise(x - step, y);
  const float dy = noise(x, y + step) - noise(x, y - step);
  return CVector2f(inverse * dy, inverse * -dx);
}

CVector2f CParticleMath::CurlNoise_PerlinOctave2dSliceXZ(float x, float z, float scale,
                                                         int octaves, float persistence,
                                                         float step) {
  const auto noise = [&](float px, float pz) __attribute__((always_inline)) {
    return AddOctaves(scale, octaves, persistence, [&](float s) {
      return CMath::Noise3d(px * s, 0.f, pz * s, skNoiseSize);
    });
  };
  const float inverse = 1.f / (step + step);
  const float dx = noise(x + step, z) - noise(x - step, z);
  const float dz = noise(x, z + step) - noise(x, z - step);
  return CVector2f(inverse * dz, inverse * -dx);
}

CVector2f CParticleMath::CurlNoise_PerlinOctave2dSliceYZ(float y, float z, float scale,
                                                         int octaves, float persistence,
                                                         float step) {
  const auto noise = [&](float py, float pz) __attribute__((always_inline)) {
    return AddOctaves(scale, octaves, persistence, [&](float s) {
      return CMath::Noise3d(0.f, py * s, pz * s, skNoiseSize);
    });
  };
  const float inverse = 1.f / (step + step);
  const float dy = noise(y + step, z) - noise(y - step, z);
  const float dz = noise(y, z + step) - noise(y, z - step);
  return CVector2f(inverse * dz, inverse * -dy);
}
