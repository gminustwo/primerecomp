#pragma once

#include "Kyoto/Math/CColor4f.hpp"

// Palettes that color blind people can tell apart: Paul Tol's. The colors are linear.
namespace NColorAccessibility {
template < ulong N >
using TPalette = CColor4f[N];

enum EQualitativeBright : int;
enum EQualitativeHighContrast : int;
enum EQualitativeVibrant : int;
enum EQualitativeMuted : int;
enum EQualitativePale : int;
enum EQualitativeDark : int;
enum EQualitativeLight : int;
enum EDivergingSunset : int;
enum EDivergingBuRd : int;
enum EDivergingPRGn : int;
enum ESequentialYlOrBr : int;
enum ESequentialIridescent : int;

const TPalette< 7 >& Qualitative_GetBright();
const CColor4f& Qualitative_SampleBright(EQualitativeBright color);
const TPalette< 5 >& Qualitative_GetHighContrast();
const CColor4f& Qualitative_SampleHighContrast(EQualitativeHighContrast color);
const TPalette< 7 >& Qualitative_GetVibrant();
const CColor4f& Qualitative_SampleVibrant(EQualitativeVibrant color);
const TPalette< 10 >& Qualitative_GetMuted();
const CColor4f& Qualitative_SampleMuted(EQualitativeMuted color);
const TPalette< 6 >& Qualitative_GetPale();
const CColor4f& Qualitative_SamplePale(EQualitativePale color);
const TPalette< 6 >& Qualitative_GetDark();
const CColor4f& Qualitative_SampleDark(EQualitativeDark color);
const TPalette< 9 >& Qualitative_GetLight();
const CColor4f& Qualitative_SampleLight(EQualitativeLight color);
const TPalette< 12 >& Diverging_GetSunset();
const CColor4f& Diverging_SampleSunset(EDivergingSunset color);
CColor4f Diverging_SmoothSampleSunset(float t); // t from -1 to 1
const TPalette< 10 >& Diverging_GetBuRd();
const CColor4f& Diverging_SampleBuRd(EDivergingBuRd color);
CColor4f Diverging_SmoothSampleBuRd(float t); // t from -1 to 1
const TPalette< 10 >& Diverging_GetPRGn();
const CColor4f& Diverging_SamplePRGn(EDivergingPRGn color);
CColor4f Diverging_SmoothSamplePRGn(float t); // t from -1 to 1
const TPalette< 10 >& Sequential_GetYlOrBr();
const CColor4f& Sequential_SampleYlOrBr(ESequentialYlOrBr color);
CColor4f Sequential_SampleSmoothYlOrBr(float t);
const TPalette< 24 >& Sequential_GetIridescent();
const CColor4f& Sequential_SampleIridescent(ESequentialIridescent color);
CColor4f Sequential_SmoothSampleIridescent(float t);
} // namespace NColorAccessibility
