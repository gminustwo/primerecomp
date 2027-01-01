#include "Kyoto/Graphics/NColorAccessibility.hpp"

#include "Kyoto/Graphics/CGraphicsMath.hpp"
#include "Kyoto/Math/CMath.hpp"

namespace NColorAccessibility {

static inline CColor4f Linear(uchar r, uchar g, uchar b) {
  return CGraphicsMath::SRGB_To_Linear(CColor4f::FromBytes(r, g, b, 255));
}

// Between two neighbors of a palette, t from 0 to 1.
template < ulong N >
static inline CColor4f SmoothSample(const TPalette< N >& colors, float t) {
  const float step = 1.f / float(N - 1);
  const ulong last = N - 1;
  const float position = t / step;
  const ulong index = ulong(__builtin_floorf(position));
  const ulong from = index < last ? index : last;
  const ulong to = from < last - 1 ? index + 1 : last;
  return CColor4f::Lerp(colors[from], colors[to], (t - __builtin_floorf(position) * step) / step);
}

const TPalette< 7 >& Qualitative_GetBright() {
  static const TPalette< 7 > sColors = {
      Linear(0x44, 0x77, 0xaa),
      Linear(0x66, 0xcc, 0xee),
      Linear(0x22, 0x88, 0x33),
      Linear(0xcc, 0xbb, 0x44),
      Linear(0xee, 0x66, 0x77),
      Linear(0xaa, 0x33, 0x77),
      Linear(0xbb, 0xbb, 0xbb),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleBright(EQualitativeBright color) { return Qualitative_GetBright()[color]; }

const TPalette< 5 >& Qualitative_GetHighContrast() {
  static const TPalette< 5 > sColors = {
      Linear(0xff, 0xff, 0xff),
      Linear(0xdd, 0xaa, 0x33),
      Linear(0xbb, 0x55, 0x66),
      Linear(0x00, 0x44, 0x88),
      Linear(0x00, 0x00, 0x00),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleHighContrast(EQualitativeHighContrast color) { return Qualitative_GetHighContrast()[color]; }

const TPalette< 7 >& Qualitative_GetVibrant() {
  static const TPalette< 7 > sColors = {
      Linear(0x00, 0x77, 0xbb),
      Linear(0x33, 0xbb, 0xee),
      Linear(0x00, 0x99, 0x88),
      Linear(0xee, 0x77, 0x33),
      Linear(0xcc, 0x33, 0x11),
      Linear(0xee, 0x33, 0x77),
      Linear(0xbb, 0xbb, 0xbb),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleVibrant(EQualitativeVibrant color) { return Qualitative_GetVibrant()[color]; }

const TPalette< 10 >& Qualitative_GetMuted() {
  static const TPalette< 10 > sColors = {
      Linear(0x33, 0x22, 0x88),
      Linear(0x88, 0xcc, 0xee),
      Linear(0x44, 0xaa, 0x99),
      Linear(0x11, 0x77, 0x33),
      Linear(0x99, 0x99, 0x33),
      Linear(0xdd, 0xcc, 0x77),
      Linear(0xcc, 0x66, 0x77),
      Linear(0x88, 0x22, 0x55),
      Linear(0xaa, 0x44, 0x99),
      Linear(0xdd, 0xdd, 0xdd),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleMuted(EQualitativeMuted color) { return Qualitative_GetMuted()[color]; }

const TPalette< 6 >& Qualitative_GetPale() {
  static const TPalette< 6 > sColors = {
      Linear(0xbb, 0xcc, 0xee),
      Linear(0xcc, 0xee, 0xff),
      Linear(0xcc, 0xdd, 0xaa),
      Linear(0xee, 0xee, 0xbb),
      Linear(0xff, 0xcc, 0xcc),
      Linear(0xdd, 0xdd, 0xdd),
  };
  return sColors;
}

const CColor4f& Qualitative_SamplePale(EQualitativePale color) { return Qualitative_GetPale()[color]; }

const TPalette< 6 >& Qualitative_GetDark() {
  static const TPalette< 6 > sColors = {
      Linear(0x22, 0x22, 0x55),
      Linear(0x22, 0x55, 0x55),
      Linear(0x22, 0x55, 0x22),
      Linear(0x66, 0x66, 0x33),
      Linear(0x66, 0x33, 0x33),
      Linear(0x55, 0x55, 0x55),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleDark(EQualitativeDark color) { return Qualitative_GetDark()[color]; }

const TPalette< 9 >& Qualitative_GetLight() {
  static const TPalette< 9 > sColors = {
      Linear(0x77, 0xaa, 0xdd),
      Linear(0x99, 0xdd, 0xff),
      Linear(0x44, 0xbb, 0x99),
      Linear(0xbb, 0xcc, 0x33),
      Linear(0xaa, 0xaa, 0x00),
      Linear(0xee, 0xdd, 0x88),
      Linear(0xee, 0x88, 0x66),
      Linear(0xff, 0xaa, 0xbb),
      Linear(0xdd, 0xdd, 0xdd),
  };
  return sColors;
}

const CColor4f& Qualitative_SampleLight(EQualitativeLight color) { return Qualitative_GetLight()[color]; }

const TPalette< 12 >& Diverging_GetSunset() {
  static const TPalette< 12 > sColors = {
      Linear(0x36, 0x4b, 0x9a),
      Linear(0x4a, 0x7b, 0xb7),
      Linear(0x6e, 0xa6, 0xcd),
      Linear(0x98, 0xca, 0xe1),
      Linear(0xc2, 0xe4, 0xef),
      Linear(0xea, 0xec, 0xcc),
      Linear(0xfe, 0xda, 0x8b),
      Linear(0xfd, 0xb3, 0x66),
      Linear(0xf6, 0x7e, 0x4b),
      Linear(0xdd, 0x3d, 0x2d),
      Linear(0xa5, 0x00, 0x26),
      Linear(0xff, 0xff, 0xff),
  };
  return sColors;
}

const CColor4f& Diverging_SampleSunset(EDivergingSunset color) { return Diverging_GetSunset()[color]; }

CColor4f Diverging_SmoothSampleSunset(float t) {
  const float position = CMath::Clamp(0.f, (t + 1.f) * 0.5f, 1.f);
  return SmoothSample(Diverging_GetSunset(), position);
}

const TPalette< 10 >& Diverging_GetBuRd() {
  static const TPalette< 10 > sColors = {
      Linear(0x21, 0x66, 0xac),
      Linear(0x43, 0x93, 0xc3),
      Linear(0x92, 0xc5, 0xde),
      Linear(0xd1, 0xe5, 0xf0),
      Linear(0xf7, 0xf7, 0xf7),
      Linear(0xfd, 0xdb, 0xc7),
      Linear(0xf4, 0xa5, 0x82),
      Linear(0xd6, 0x60, 0x4d),
      Linear(0xb2, 0x18, 0x2b),
      Linear(0xff, 0xee, 0x99),
  };
  return sColors;
}

const CColor4f& Diverging_SampleBuRd(EDivergingBuRd color) { return Diverging_GetBuRd()[color]; }

CColor4f Diverging_SmoothSampleBuRd(float t) {
  const float position = CMath::Clamp(0.f, (t + 1.f) * 0.5f, 1.f);
  return SmoothSample(Diverging_GetBuRd(), position);
}

const TPalette< 10 >& Diverging_GetPRGn() {
  static const TPalette< 10 >& sColors = TPalette< 10 >{
      Linear(0x76, 0x2a, 0x83),
      Linear(0x99, 0x70, 0xab),
      Linear(0xc2, 0xa5, 0xcf),
      Linear(0xe7, 0xd4, 0xe8),
      Linear(0xf7, 0xf7, 0xf7),
      Linear(0xd9, 0xf0, 0xd3),
      Linear(0xac, 0xd3, 0x9e),
      Linear(0x5a, 0xae, 0x61),
      Linear(0x1b, 0x78, 0x37),
      Linear(0xff, 0xee, 0x99),
  };
  return sColors;
}

const CColor4f& Diverging_SamplePRGn(EDivergingPRGn color) { return Diverging_GetPRGn()[color]; }

CColor4f Diverging_SmoothSamplePRGn(float t) {
  const float position = CMath::Clamp(0.f, (t + 1.f) * 0.5f, 1.f);
  return SmoothSample(Diverging_GetPRGn(), position);
}

const TPalette< 10 >& Sequential_GetYlOrBr() {
  static const TPalette< 10 > sColors = {
      Linear(0xff, 0xff, 0xe5),
      Linear(0xff, 0xf7, 0xbc),
      Linear(0xfe, 0xe3, 0x91),
      Linear(0xfe, 0xc4, 0x4f),
      Linear(0xfb, 0x9a, 0x29),
      Linear(0xec, 0x70, 0x14),
      Linear(0xcc, 0x4c, 0x02),
      Linear(0x99, 0x34, 0x04),
      Linear(0x66, 0x25, 0x06),
      Linear(0x88, 0x88, 0x88),
  };
  return sColors;
}

const CColor4f& Sequential_SampleYlOrBr(ESequentialYlOrBr color) { return Sequential_GetYlOrBr()[color]; }

CColor4f Sequential_SampleSmoothYlOrBr(float t) {
  const float position = CMath::Clamp(0.f, t, 1.f);
  return SmoothSample(Sequential_GetYlOrBr(), position);
}

const TPalette< 24 >& Sequential_GetIridescent() {
  static const TPalette< 24 > sColors = {
      Linear(0xfe, 0xfb, 0xe9),
      Linear(0xfc, 0xf7, 0xe7),
      Linear(0xf5, 0xf3, 0xc1),
      Linear(0xea, 0xf0, 0xb5),
      Linear(0xdd, 0xec, 0xbf),
      Linear(0xd0, 0xe7, 0xca),
      Linear(0xc2, 0xe3, 0xd2),
      Linear(0xb5, 0xdd, 0xd8),
      Linear(0xa8, 0xd8, 0xdc),
      Linear(0x9b, 0xd2, 0xe1),
      Linear(0x8d, 0xcb, 0xe4),
      Linear(0x81, 0xc4, 0xe7),
      Linear(0x7b, 0xbc, 0xe7),
      Linear(0x7e, 0xb2, 0xe4),
      Linear(0x88, 0xa5, 0xdd),
      Linear(0x93, 0x98, 0xd2),
      Linear(0x9b, 0x8a, 0xc4),
      Linear(0x9d, 0x7d, 0xb2),
      Linear(0x9a, 0x70, 0x9e),
      Linear(0x90, 0x63, 0x88),
      Linear(0x80, 0x57, 0x70),
      Linear(0x68, 0x49, 0x57),
      Linear(0x46, 0x35, 0x3a),
      Linear(0x99, 0x99, 0x99),
  };
  return sColors;
}

const CColor4f& Sequential_SampleIridescent(ESequentialIridescent color) { return Sequential_GetIridescent()[color]; }

CColor4f Sequential_SmoothSampleIridescent(float t) {
  const float position = CMath::Clamp(0.f, t, 1.f);
  return SmoothSample(Sequential_GetIridescent(), position);
}

} // namespace NColorAccessibility
