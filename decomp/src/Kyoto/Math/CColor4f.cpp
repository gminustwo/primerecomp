#include "Kyoto/Math/CColor4f.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

CColor4f::CColor4f(CInputStream& in)
: mR(in.ReadReal32()), mG(in.ReadReal32()), mB(in.ReadReal32()), mA(in.ReadReal32()) {}

void CColor4f::PutTo(COutputStream& out) const {
  out.WriteReal32(mR);
  out.WriteReal32(mG);
  out.WriteReal32(mB);
  out.WriteReal32(mA);
}

CColor4f CColor4f::FromBytes(uchar r, uchar g, uchar b, uchar a) {
  constexpr float scale = 1.0f / 255.0f;
  return CColor4f(float(r) * scale, float(g) * scale, float(b) * scale, float(a) * scale);
}

CColor4f CColor4f::FromVector3f(const CVector3f& rgb, float a) {
  return CColor4f(rgb.GetX(), rgb.GetY(), rgb.GetZ(), a);
}

CColor4f CColor4f::FromVector4f(const CVector4f& rgba) {
  return CColor4f(rgba.GetX(), rgba.GetY(), rgba.GetZ(), rgba.GetW());
}

CColor4f CColor4f::Add(const CColor4f& a, const CColor4f& b) {
  return CColor4f(a.mR + b.mR, a.mG + b.mG, a.mB + b.mB, a.mA + b.mA);
}

CColor4f CColor4f::AddRGB(const CColor4f& a, const CColor4f& b, float alpha) {
  return CColor4f(a.mR + b.mR, a.mG + b.mG, a.mB + b.mB, alpha);
}

CColor4f CColor4f::Lerp(const CColor4f& from, const CColor4f& to, float t) {
  const float rest = 1.0f - t;
  return CColor4f(rest * from.mR + to.mR * t, rest * from.mG + to.mG * t, rest * from.mB + to.mB * t,
                  rest * from.mA + to.mA * t);
}

CColor4f CColor4f::Clamp(const CColor4f& color, float min, float max) {
  return CColor4f(CMath::Clamp(min, color.mR, max), CMath::Clamp(min, color.mG, max),
                  CMath::Clamp(min, color.mB, max), CMath::Clamp(min, color.mA, max));
}

CColor4f CColor4f::Clamp(const CColor4f& color, const CColor4f& min, const CColor4f& max) {
  return CColor4f(CMath::Clamp(min.mR, color.mR, max.mR), CMath::Clamp(min.mG, color.mG, max.mG),
                  CMath::Clamp(min.mB, color.mB, max.mB), CMath::Clamp(min.mA, color.mA, max.mA));
}

CColor4f CColor4f::Modulate(const CColor4f& a, const CColor4f& b) {
  return CColor4f(a.mR * b.mR, a.mG * b.mG, a.mB * b.mB, a.mA * b.mA);
}

CColor4f CColor4f::Scale(const CColor4f& color, float scale) {
  return CColor4f(color.mR * scale, color.mG * scale, color.mB * scale, color.mA * scale);
}

CColor4f CColor4f::ScaleRGB(const CColor4f& color, float scale) {
  return CColor4f(color.mR * scale, color.mG * scale, color.mB * scale, color.mA);
}

CColor4f CColor4f::ByElementMin(const CColor4f& a, const CColor4f& b) {
  return CColor4f(a.mR < b.mR ? a.mR : b.mR, a.mG < b.mG ? a.mG : b.mG, a.mB < b.mB ? a.mB : b.mB,
                  a.mA < b.mA ? a.mA : b.mA);
}

CColor4f CColor4f::ByElementMax(const CColor4f& a, const CColor4f& b) {
  return CColor4f(b.mR < a.mR ? a.mR : b.mR, b.mG < a.mG ? a.mG : b.mG, b.mB < a.mB ? a.mB : b.mB,
                  b.mA < a.mA ? a.mA : b.mA);
}

bool close_enough(const CColor4f& a, const CColor4f& b, float epsilon) {
  return __builtin_fabsf(a.GetRed() - b.GetRed()) < epsilon &&
         __builtin_fabsf(a.GetGreen() - b.GetGreen()) < epsilon &&
         __builtin_fabsf(a.GetBlue() - b.GetBlue()) < epsilon &&
         __builtin_fabsf(a.GetAlpha() - b.GetAlpha()) < epsilon;
}
