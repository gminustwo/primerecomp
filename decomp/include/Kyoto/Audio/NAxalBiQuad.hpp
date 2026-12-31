#pragma once

#include "types.h"

class CInputStream;

namespace nn {
namespace audio {
struct BiquadFilterParameter;
}
} // namespace nn

// Filters with two poles and two zeros, as the console's audio library takes them.
namespace NAxalBiQuad {

// The coefficients in 1/16384ths. The names are the usual ones.
struct SBiQuadFilter {
  inline SBiQuadFilter() : mB0(0), mB1(0), mB2(0), mA1(0), mA2(0) {}
  SBiQuadFilter(float b0, float b1, float b2, float a1, float a2);
  explicit SBiQuadFilter(CInputStream& in);

  short mB0;
  short mB1;
  short mB2;
  short mA1; // these two with their signs turned around
  short mA2;
};
CHECK_SIZEOF(SBiQuadFilter, 0xa);

void LoadBiQuad(const SBiQuadFilter& filter, nn::audio::BiquadFilterParameter& out);

// Frequencies and rates in Hz, gains in dB. False when nothing useful came out; the filter is all 0 then.
bool CalculateLowPassFilter(uint frequency, uint sampleRate, SBiQuadFilter& out); // with one pole
bool CalculateLowPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out);
bool CalculateHighPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out);
bool CalculateBandPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out);
bool CalculateNotchFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out);
bool CalculatePeakFilter(uint frequency, float q, float gain, uint sampleRate, SBiQuadFilter& out);
bool CalculateLowShelfFilter(uint frequency, float gain, uint sampleRate, SBiQuadFilter& out);
bool CalculateHighShelfFilter(uint frequency, float gain, uint sampleRate, SBiQuadFilter& out);
bool CalculateDCFilter(SBiQuadFilter& out); // takes out what doesn't change

} // namespace NAxalBiQuad
