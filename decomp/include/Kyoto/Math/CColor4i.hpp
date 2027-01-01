#pragma once

#include "types.h"

class CColor4f;
class CInputStream;
class COutputStream;

// CColor4f in bytes, 0 to 255.
class CColor4i {
public:
  enum EChannel { kC_Red, kC_Green, kC_Blue, kC_Alpha };

  CColor4i() = default;
  constexpr CColor4i(uchar r, uchar g, uchar b, uchar a) : mR(r), mG(g), mB(b), mA(a) {}
  CColor4i(float r, float g, float b, float a);
  CColor4i(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static CColor4i FromColor4f(const CColor4f& color);
  static CColor4i Add(const CColor4i& a, const CColor4i& b); // stops at 255
  static CColor4i Clamp(const CColor4i& color, uchar min, uchar max);
  static CColor4i Clamp(const CColor4i& color, const CColor4i& min, const CColor4i& max);
  static void AsColor4fWithRGBScale(CColor4f* out, const CColor4i& color, float scale);
  static void AsColor4fWithRGBAScale(CColor4f* out, const CColor4i& color, float scale);
  static void AsColor4fWithRGBAScale(CColor4f* out, const CColor4i& color, const CColor4f& scale);

  float GetNormalizedRed() const;
  float GetNormalizedGreen() const;
  float GetNormalizedBlue() const;
  float GetNormalizedAlpha() const;
  float GetNormalizedComponent(EChannel channel) const;
  CColor4f AsColor4f() const;

  inline uchar GetRed() const { return mR; }
  inline uchar GetGreen() const { return mG; }
  inline uchar GetBlue() const { return mB; }
  inline uchar GetAlpha() const { return mA; }

private:
  uchar mR;
  uchar mG;
  uchar mB;
  uchar mA;
};
CHECK_SIZEOF(CColor4i, 0x4);
