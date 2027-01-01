#include "Kyoto/Math/CColor4f16.hpp"

#include "Kyoto/Graphics/NGraphicsFormatConversion.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CColor4i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

using NGraphicsFormatConversion::convert_float16_to_float32;
using NGraphicsFormatConversion::convert_float32_to_float16;

static const float kNormalize = 1.f / 255.f;

CColor4f16::CColor4f16(float r, float g, float b, float a)
: mR(convert_float32_to_float16(r))
, mG(convert_float32_to_float16(g))
, mB(convert_float32_to_float16(b))
, mA(convert_float32_to_float16(a)) {}

CColor4f16::CColor4f16(CInputStream& in)
: mR(in.ReadUint16()), mG(in.ReadUint16()), mB(in.ReadUint16()), mA(in.ReadUint16()) {}

void CColor4f16::PutTo(COutputStream& out) const {
  out.WriteUint16(mR);
  out.WriteUint16(mG);
  out.WriteUint16(mB);
  out.WriteUint16(mA);
}

inline CColor4f CColor4f16::AsColor4f() const {
  return CColor4f(GetRed(), GetGreen(), GetBlue(), GetAlpha());
}

CColor4f16 CColor4f16::FromBytes(uchar r, uchar g, uchar b, uchar a) {
  return CColor4f16(r * kNormalize, g * kNormalize, b * kNormalize, a * kNormalize);
}

CColor4f16 CColor4f16::FromVector3f(const CVector3f& rgb, float a) {
  return CColor4f16(rgb.GetX(), rgb.GetY(), rgb.GetZ(), a);
}

CColor4f16 CColor4f16::FromVector4f(const CVector4f& rgba) {
  return CColor4f16(rgba.GetX(), rgba.GetY(), rgba.GetZ(), rgba.GetW());
}

CColor4f16 CColor4f16::FromColor4f(const CColor4f& color) {
  return CColor4f16(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

CColor4f16 CColor4f16::FromColor4i(const CColor4i& color) {
  return FromBytes(color.GetRed(), color.GetGreen(), color.GetBlue(), color.GetAlpha());
}

float CColor4f16::GetRed() const { return convert_float16_to_float32(mR); }

float CColor4f16::GetGreen() const { return convert_float16_to_float32(mG); }

float CColor4f16::GetBlue() const { return convert_float16_to_float32(mB); }

float CColor4f16::GetAlpha() const { return convert_float16_to_float32(mA); }

float CColor4f16::GetChannel(int channel) const {
  return convert_float16_to_float32((&mR)[channel]);
}

void CColor4f16::SetRed(float v) { mR = convert_float32_to_float16(v); }

void CColor4f16::SetGreen(float v) { mG = convert_float32_to_float16(v); }

void CColor4f16::SetBlue(float v) { mB = convert_float32_to_float16(v); }

void CColor4f16::SetAlpha(float v) { mA = convert_float32_to_float16(v); }

void CColor4f16::SetChannel(int channel, float v) {
  (&mR)[channel] = convert_float32_to_float16(v);
}

CColor4f16 CColor4f16::WithAlphaOf(float alpha) const {
  return CColor4f16(*this, ushort(convert_float32_to_float16(alpha)));
}

CColor4f16 CColor4f16::WithAlphaModulatedBy(float alpha) const {
  return WithAlphaOf(GetAlpha() * alpha);
}

CColor4f16 CColor4f16::Add(const CColor4f16& a, const CColor4f16& b) {
  return FromColor4f(CColor4f::Add(a.AsColor4f(), b.AsColor4f()));
}

CColor4f16 CColor4f16::AddRGB(const CColor4f16& a, const CColor4f16& b, float alpha) {
  return FromColor4f(CColor4f::AddRGB(a.AsColor4f(), b.AsColor4f(), alpha));
}

CColor4f16 CColor4f16::Lerp(const CColor4f16& from, const CColor4f16& to, float t) {
  return FromColor4f(CColor4f::Lerp(from.AsColor4f(), to.AsColor4f(), t));
}

CColor4f16 CColor4f16::Clamp(const CColor4f16& color, float min, float max) {
  return FromColor4f(CColor4f::Clamp(color.AsColor4f(), min, max));
}

CColor4f16 CColor4f16::Clamp(const CColor4f16& color, const CColor4f16& min,
                             const CColor4f16& max) {
  return FromColor4f(CColor4f::Clamp(color.AsColor4f(), min.AsColor4f(), max.AsColor4f()));
}

CColor4f16 CColor4f16::Modulate(const CColor4f16& a, const CColor4f16& b) {
  return FromColor4f(CColor4f::Modulate(a.AsColor4f(), b.AsColor4f()));
}

CColor4f16 CColor4f16::Scale(const CColor4f16& color, float scale) {
  return FromColor4f(CColor4f::Scale(color.AsColor4f(), scale));
}

CColor4f16 CColor4f16::ScaleRGB(const CColor4f16& color, float scale) {
  return FromColor4f(CColor4f::ScaleRGB(color.AsColor4f(), scale));
}

const CColor4f16& CColor4f16::Black() {
  static const CColor4f16 kBlack(0.f, 0.f, 0.f, 1.f);
  return kBlack;
}

const CColor4f16& CColor4f16::White() {
  static const CColor4f16 kWhite(1.f, 1.f, 1.f, 1.f);
  return kWhite;
}

bool close_enough(const CColor4f16& a, const CColor4f16& b, float epsilon) {
  return __builtin_fabsf(a.GetRed() - b.GetRed()) < epsilon &&
         __builtin_fabsf(a.GetGreen() - b.GetGreen()) < epsilon &&
         __builtin_fabsf(a.GetBlue() - b.GetBlue()) < epsilon &&
         __builtin_fabsf(a.GetAlpha() - b.GetAlpha()) < epsilon;
}
