#include "Kyoto/Math/CColor4i.hpp"

#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static const float kNormalize = 1.f / 255.f;

static inline uchar Limit(uchar v, uchar min, uchar max) { return v < min ? min : v > max ? max : v; }

static inline uchar AddLimited(uchar a, uchar b) {
  const uint sum = uint(a) + uint(b);
  return sum < 255 ? sum : 255;
}

CColor4i::CColor4i(float r, float g, float b, float a)
: mR(uchar(int(r * 255.f)))
, mG(uchar(int(g * 255.f)))
, mB(uchar(int(b * 255.f)))
, mA(uchar(int(a * 255.f))) {}

CColor4i::CColor4i(CInputStream& in)
: mR(in.ReadUint8()), mG(in.ReadUint8()), mB(in.ReadUint8()), mA(in.ReadUint8()) {}

void CColor4i::PutTo(COutputStream& out) const {
  out.WriteUint8(mR);
  out.WriteUint8(mG);
  out.WriteUint8(mB);
  out.WriteUint8(mA);
}

CColor4i CColor4i::FromColor4f(const CColor4f& color) {
  return CColor4i(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

CColor4i CColor4i::Add(const CColor4i& a, const CColor4i& b) {
  return CColor4i(AddLimited(a.mR, b.mR), AddLimited(a.mG, b.mG), AddLimited(a.mB, b.mB),
                  AddLimited(a.mA, b.mA));
}

CColor4i CColor4i::Clamp(const CColor4i& color, uchar min, uchar max) {
  return CColor4i(Limit(color.mR, min, max), Limit(color.mG, min, max), Limit(color.mB, min, max),
                  Limit(color.mA, min, max));
}

CColor4i CColor4i::Clamp(const CColor4i& color, const CColor4i& min, const CColor4i& max) {
  return CColor4i(Limit(color.mR, min.mR, max.mR), Limit(color.mG, min.mG, max.mG),
                  Limit(color.mB, min.mB, max.mB), Limit(color.mA, min.mA, max.mA));
}

float CColor4i::GetNormalizedRed() const { return mR * kNormalize; }

float CColor4i::GetNormalizedGreen() const { return mG * kNormalize; }

float CColor4i::GetNormalizedBlue() const { return mB * kNormalize; }

float CColor4i::GetNormalizedAlpha() const { return mA * kNormalize; }

float CColor4i::GetNormalizedComponent(EChannel channel) const {
  return (&mR)[channel] * kNormalize;
}

CColor4f CColor4i::AsColor4f() const {
  return CColor4f(mR * kNormalize, mG * kNormalize, mB * kNormalize, mA * kNormalize);
}

void CColor4i::AsColor4fWithRGBScale(CColor4f* out, const CColor4i& color, float scale) {
  const float s = scale * kNormalize;
  *out = CColor4f(s * color.mR, s * color.mG, s * color.mB, color.mA * kNormalize);
}

void CColor4i::AsColor4fWithRGBAScale(CColor4f* out, const CColor4i& color, float scale) {
  const float s = scale * kNormalize;
  *out = CColor4f(s * color.mR, s * color.mG, s * color.mB, s * color.mA);
}

void CColor4i::AsColor4fWithRGBAScale(CColor4f* out, const CColor4i& color,
                                      const CColor4f& scale) {
  *out = CColor4f(scale.GetRed() * (color.mR * kNormalize),
                  scale.GetGreen() * (color.mG * kNormalize),
                  scale.GetBlue() * (color.mB * kNormalize),
                  scale.GetAlpha() * (color.mA * kNormalize));
}
