#include "Kyoto/Audio/NAxalBiQuad.hpp"

#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "libm.h"
#include "nn/audio.hpp"

namespace NAxalBiQuad {

static const float skSqrt2 = 1.4142135f;

static inline short ToFixed(float v) {
  if (v >= 32767.f / 16384.f) {
    return 0x7fff;
  }
  if (v <= -2.f) {
    return -0x8000;
  }
  return short(int(v * 16384.f));
}

SBiQuadFilter::SBiQuadFilter(float b0, float b1, float b2, float a1, float a2)
: mB0(ToFixed(b0)), mB1(ToFixed(b1)), mB2(ToFixed(b2)), mA1(ToFixed(a1)), mA2(ToFixed(a2)) {}

SBiQuadFilter::SBiQuadFilter(CInputStream& in)
: mB0(ToFixed(in.ReadReal32()))
, mB1(ToFixed(in.ReadReal32()))
, mB2(ToFixed(in.ReadReal32()))
, mA1(ToFixed(in.ReadReal32()))
, mA2(ToFixed(in.ReadReal32())) {}

void LoadBiQuad(const SBiQuadFilter& filter, nn::audio::BiquadFilterParameter& out) {
  out.enable = true;
  out.numerator[0] = filter.mB0;
  out.numerator[1] = filter.mB1;
  out.numerator[2] = filter.mB2;
  out.denominator[0] = filter.mA1;
  out.denominator[1] = filter.mA2;
}

// What the bilinear transform makes of a frequency, which has to stay below half the rate.
static inline float WarpFrequency(uint frequency, uint sampleRate) {
  const uint highest = sampleRate / 2 - 1;
  const uint used = frequency < highest ? frequency : highest;
  return tanf(float(used) * 3.1415927f / float(sampleRate));
}

static inline bool Finish(SBiQuadFilter& out) {
  if (out.mB0 == out.mB1) {
    out = SBiQuadFilter();
    return false;
  }
  return true;
}

bool CalculateLowPassFilter(uint frequency, uint sampleRate, SBiQuadFilter& out) {
  const uint highest = sampleRate / 2 - 1;
  const uint used = frequency < highest ? frequency : highest;
  const short a1 = ToFixed(expf(float(used) * -6.2831855f / float(sampleRate)));
  out.mB0 = short(0x4000 - a1);
  out.mB1 = 0;
  out.mB2 = 0;
  out.mA1 = a1;
  out.mA2 = 0;
  return true;
}

bool CalculateLowPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float kk = k * k;
  const float kq = k * FastReciprocalF(q);
  const float norm = FastReciprocalF(kk + 1.f + kq);
  out = SBiQuadFilter(kk * norm, (kk + kk) * norm, kk * norm, norm * -(kk + kk - 2.f), norm * -(kk + 1.f - kq));
  return Finish(out);
}

bool CalculateHighPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float kk = k * k;
  const float kq = k * FastReciprocalF(q);
  const float norm = FastReciprocalF(kk + (kq + 1.f));
  out = SBiQuadFilter(norm, norm * -2.f, norm, norm * -(kk + kk - 2.f), norm * -(kk + (1.f - kq)));
  return Finish(out);
}

bool CalculateBandPassFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float kk = k * k;
  const float kq = k * FastReciprocalF(q);
  const float norm = FastReciprocalF(kk + 1.f + kq);
  out = SBiQuadFilter(kq * norm, norm * 0.f, norm * -kq, norm * -(kk + kk - 2.f), norm * -(kk + 1.f - kq));
  return Finish(out);
}

bool CalculateNotchFilter(uint frequency, float q, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float kk = k * k;
  const float kq = k * FastReciprocalF(q);
  const float sum = kk + 1.f;
  const float norm = FastReciprocalF(sum + kq);
  const float difference = kk + kk - 2.f;
  out = SBiQuadFilter(sum * norm, difference * norm, sum * norm, norm * -difference, norm * -(sum - kq));
  return Finish(out);
}

bool CalculatePeakFilter(uint frequency, float q, float gain, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float scale = NAxal::ConvertDbToScale(__builtin_fabsf(gain));
  const float kq = k * FastReciprocalF(q);
  const float sum = k * k + 1.f;
  const float difference = (k * k - 1.f) + (k * k - 1.f);
  const float above = gain >= 0.f ? scale * kq : kq;
  const float below = gain >= 0.f ? kq : scale * kq;
  const float norm = FastReciprocalF(sum + below);
  out = SBiQuadFilter((sum + above) * norm, difference * norm, norm * (sum - above), norm * -difference,
                      norm * -(sum - below));
  return Finish(out);
}

bool CalculateLowShelfFilter(uint frequency, float gain, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float scale = NAxal::ConvertDbToScale(__builtin_fabsf(gain));
  const float ks = k * CMath::SqrtF(scale + scale);
  const float k2 = k * skSqrt2;
  const float kk = k * k;
  const float kkv = scale * kk;
  if (gain >= 0.f) {
    const float norm = FastReciprocalF(kk + (k2 + 1.f));
    out = SBiQuadFilter((kkv + (ks + 1.f)) * norm, (kkv + kkv - 2.f) * norm, (kkv + (1.f - ks)) * norm,
                        norm * -((kk - 1.f) + (kk - 1.f)), norm * -(kk + (1.f - k2)));
  } else {
    const float norm = FastReciprocalF(kkv + (ks + 1.f));
    out = SBiQuadFilter((kk + (k2 + 1.f)) * norm, (kk + kk - 2.f) * norm, (kk + (1.f - k2)) * norm,
                        norm * -(kkv + kkv - 2.f), norm * -(kkv + (1.f - ks)));
  }
  return Finish(out);
}

bool CalculateHighShelfFilter(uint frequency, float gain, uint sampleRate, SBiQuadFilter& out) {
  const float k = WarpFrequency(frequency, sampleRate);
  const float scale = NAxal::ConvertDbToScale(__builtin_fabsf(gain));
  const float ks = k * CMath::SqrtF(scale + scale);
  const float k2 = k * skSqrt2;
  const float kk = k * k;
  if (gain >= 0.f) {
    const float norm = FastReciprocalF(kk + (k2 + 1.f));
    out = SBiQuadFilter((kk + (scale + ks)) * norm, ((kk - scale) + (kk - scale)) * norm, (kk + (scale - ks)) * norm,
                        norm * -(kk + kk - 2.f), norm * -(kk + (1.f - k2)));
  } else {
    const float norm = FastReciprocalF(kk + (scale + ks));
    out = SBiQuadFilter((kk + (k2 + 1.f)) * norm, (kk + kk - 2.f) * norm, (kk + (1.f - k2)) * norm,
                        norm * -((kk - scale) + (kk - scale)), norm * -(kk + (scale - ks)));
  }
  return Finish(out);
}

bool CalculateDCFilter(SBiQuadFilter& out) {
  out.mB0 = 0x4000;
  out.mB1 = -0x4000;
  out.mB2 = 0;
  out.mA1 = 0x3fae;
  out.mA2 = 0;
  return true;
}

} // namespace NAxalBiQuad
