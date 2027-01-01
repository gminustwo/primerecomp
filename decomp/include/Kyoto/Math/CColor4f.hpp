#pragma once

#include "types.h"

class CInputStream;
class COutputStream;
class CVector3f;
class CVector4f;

// Red, green, blue and alpha, normally from 0 to 1.
class CColor4f {
public:
  inline CColor4f() : mR(0.0f), mG(0.0f), mB(0.0f), mA(0.0f) {}
  constexpr CColor4f(float r, float g, float b, float a = 1.0f) : mR(r), mG(g), mB(b), mA(a) {}
  CColor4f(CInputStream& in);

  void PutTo(COutputStream& out) const;

  static CColor4f FromBytes(uchar r, uchar g, uchar b, uchar a);
  static CColor4f FromVector3f(const CVector3f& rgb, float a);
  static CColor4f FromVector4f(const CVector4f& rgba);

  static CColor4f Add(const CColor4f& a, const CColor4f& b);
  static CColor4f AddRGB(const CColor4f& a, const CColor4f& b, float alpha);
  static CColor4f Lerp(const CColor4f& from, const CColor4f& to, float t);
  static CColor4f Clamp(const CColor4f& color, float min, float max);
  static CColor4f Clamp(const CColor4f& color, const CColor4f& min, const CColor4f& max);
  static CColor4f Modulate(const CColor4f& a, const CColor4f& b);
  static CColor4f Scale(const CColor4f& color, float scale);
  static CColor4f ScaleRGB(const CColor4f& color, float scale); // the alpha stays
  static CColor4f ByElementMin(const CColor4f& a, const CColor4f& b);
  static CColor4f ByElementMax(const CColor4f& a, const CColor4f& b);

  inline float GetRed() const { return mR; }
  inline float GetGreen() const { return mG; }
  inline float GetBlue() const { return mB; }
  inline float GetAlpha() const { return mA; }
  inline void SetRed(float red) { mR = red; }
  inline void SetGreen(float green) { mG = green; }
  inline void SetBlue(float blue) { mB = blue; }
  inline void SetAlpha(float alpha) { mA = alpha; }

private:
  float mR;
  float mG;
  float mB;
  float mA;
};
CHECK_SIZEOF(CColor4f, 0x10);
