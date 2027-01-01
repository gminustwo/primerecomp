#pragma once

#include "types.h"

class CColor4f;
class CColor4i;
class CInputStream;
class COutputStream;
class CVector3f;
class CVector4f;

// CColor4f in half floats, as the graphics card reads them.
class CColor4f16 {
public:
  CColor4f16() = default;
  CColor4f16(float r, float g, float b, float a);
  CColor4f16(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static CColor4f16 FromBytes(uchar r, uchar g, uchar b, uchar a);
  static CColor4f16 FromVector3f(const CVector3f& rgb, float a);
  static CColor4f16 FromVector4f(const CVector4f& rgba);
  static CColor4f16 FromColor4f(const CColor4f& color);
  static CColor4f16 FromColor4i(const CColor4i& color);
  static const CColor4f16& Black();
  static const CColor4f16& White();

  static CColor4f16 Add(const CColor4f16& a, const CColor4f16& b);
  static CColor4f16 AddRGB(const CColor4f16& a, const CColor4f16& b, float alpha);
  static CColor4f16 Lerp(const CColor4f16& from, const CColor4f16& to, float t);
  static CColor4f16 Clamp(const CColor4f16& color, float min, float max);
  static CColor4f16 Clamp(const CColor4f16& color, const CColor4f16& min, const CColor4f16& max);
  static CColor4f16 Modulate(const CColor4f16& a, const CColor4f16& b);
  static CColor4f16 Scale(const CColor4f16& color, float scale);
  static CColor4f16 ScaleRGB(const CColor4f16& color, float scale);

  float GetRed() const;
  float GetGreen() const;
  float GetBlue() const;
  float GetAlpha() const;
  float GetChannel(int channel) const;
  void SetRed(float v);
  void SetGreen(float v);
  void SetBlue(float v);
  void SetAlpha(float v);
  void SetChannel(int channel, float v);
  CColor4f16 WithAlphaOf(float alpha) const;
  CColor4f16 WithAlphaModulatedBy(float alpha) const;

private:
  constexpr CColor4f16(const CColor4f16& rgb, ushort a)
  : mR(rgb.mR), mG(rgb.mG), mB(rgb.mB), mA(a) {}

  inline CColor4f AsColor4f() const;

  ushort mR;
  ushort mG;
  ushort mB;
  ushort mA;
};
CHECK_SIZEOF(CColor4f16, 0x8);
