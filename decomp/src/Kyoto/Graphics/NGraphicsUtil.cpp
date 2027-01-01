#include "Kyoto/Graphics/NGraphicsUtil.hpp"

// Found out at the first call. The name is a guess.
static inline float PixelsToWorld(float pixels) { return pixels / 100.f; }

float NGraphicsUtil::NativePixelPerfectScaleX() {
  static const float skScale = PixelsToWorld(1.f);
  return skScale;
}

float NGraphicsUtil::NativePixelPerfectScaleY() {
  static const float skScale = PixelsToWorld(1.f);
  return skScale;
}
