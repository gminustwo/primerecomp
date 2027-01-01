#include "Kyoto/Audio/NAxal.hpp"

#include "Kyoto/Audio/NAxalBiQuad.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "libm.h"

extern "C" {
char* strstr(const char* text, const char* part);
long strtol(const char* text, char** end, int base);
double strtod(const char* text, char** end);
}

namespace NAxal {

static const float skSilence = -96.f;                 // in dB
static const float skQuietestSample = 1.f / 65535.f;
static const float skButterworthQ = 0.70710677f;      // what a filter with one pole does, more or less
static const char skFilterNames[] = "LPHPBPNTPKLSHSLCDC";
static const SFilterSettings skNoFilter(kFT_None, 0, 0.f, 0.f);

// Late, straight and early ones, along both axes from 0 to 1.
static const CVector2f skFallOffs[3][5] = {
    {CVector2f(0.f, 1.f), CVector2f(0.9f, 0.97f), CVector2f(0.95f, 0.95f), CVector2f(0.97f, 0.9f),
     CVector2f(1.f, 0.f)},
    {CVector2f(0.f, 1.f), CVector2f(0.25f, 0.75f), CVector2f(0.5f, 0.5f), CVector2f(0.75f, 0.25f),
     CVector2f(1.f, 0.f)},
    {CVector2f(0.f, 1.f), CVector2f(0.03f, 0.1f), CVector2f(0.05f, 0.05f), CVector2f(0.1f, 0.03f),
     CVector2f(1.f, 0.f)},
};

uint GetMaximumFilterFrequency() { return RProductionFlags::gAudioOutputRate / 2; }

uint GetSampleRate() { return RProductionFlags::gAudioOutputRate; }

float ConvertMIDICCToDb(uchar value) {
  if (value == 0) {
    return skSilence;
  }
  if (value == 127) {
    return 0.f;
  }
  return log10f(float(value) / 127.f) * 40.f;
}

float ConvertMIDICCToScale(uchar value) {
  const float v = float(value) / 127.f;
  return v * v;
}

float ConvertMIDIBendToNormalized(int bend) {
  if (bend == 0x2000) {
    return 0.f;
  }
  if (bend <= 0) {
    return -1.f;
  }
  if (bend >= 0x4000) {
    return 1.f;
  }
  return float(bend - 0x2000) * (1.f / 8192.f);
}

float ConvertDbToSaturatedScale(float db) {
  if (db >= 0.f) {
    return 1.f;
  }
  if (db <= -95.f) {
    return 0.f;
  }
  return powf(10.f, db * 0.05f);
}

float ConvertDbToScale(float db) { return powf(10.f, db * 0.05f); }

float ConvertScaleToDb(float scale) {
  static const float skQuietest = __builtin_powf(10.f, skSilence * 0.05f);
  static const float skFactor = 20.f / __builtin_logf(10.f);
  if (scale <= skQuietest) {
    return skSilence;
  }
  return skFactor * logf(scale);
}

float LogFadeDb(float db, float t) {
  if (t <= 0.f) {
    return db > 0.f ? 0.f : skSilence;
  }
  if (t >= 1.f) {
    return db;
  }
  return ConvertScaleToDb(t) + db;
}

float LogFadeRelativeDb(float db, float t) {
  if (db == 0.f || t <= 0.f) {
    return 0.f;
  }
  if (t >= 1.f) {
    return db;
  }
  return ConvertScaleToDb((ConvertDbToScale(db) - 1.f) * t + 1.f);
}

float ConvertCentsToFrequencyMultiplier(float cents) { return exp2f(cents * FastReciprocalF(1200.f)); }

// Fills in one between two of the curves.
static inline void InterpolateFallOff(TFallOffVector& out, float start, float length, float curve) {
  const bool late = curve < 0.f;
  const float t = late ? curve + 1.f : curve;
  const CVector2f* const a = late ? skFallOffs[0] : skFallOffs[1];
  const CVector2f* const b = late ? skFallOffs[1] : skFallOffs[2];
  for (int i = 0; i < 5; ++i) {
    const float x = (1.f - t) * a[i].GetX() + t * b[i].GetX();
    const float y = (1.f - t) * a[i].GetY() + t * b[i].GetY();
    out.push_back(CVector2f(x * length + start, y));
  }
}

TFallOffVector CalculateFallOffVector(float min, float max, float curve) {
  TFallOffVector out;
  if (curve <= 1.f && min < max && curve >= -1.f) {
    InterpolateFallOff(out, min, max - min, curve);
  }
  return out;
}

TFallOffVector CalculateFadeInVector(float time, float curve) {
  TFallOffVector out;
  if (time > 0.f) {
    InterpolateFallOff(out, 0.f, time, -curve);
    for (int i = 0; i < 5; ++i) {
      out[i].SetY(1.f - out[i].GetY());
    }
  }
  return out;
}

TFallOffVector CalculateFadeOutVector(float time, float curve) {
  TFallOffVector out;
  if (time > 0.f) {
    InterpolateFallOff(out, 0.f, time, curve);
  }
  return out;
}

TFallOffVector CalculatePartialFadeOutVector(float start, float volume, float time, float curve) {
  TFallOffVector out;
  if (time > 0.f) {
    InterpolateFallOff(out, start, time, curve);
    for (int i = 0; i < 5; ++i) {
      out[i].SetY(out[i].GetY() * volume);
    }
  }
  return out;
}

// Not the curve's other way round, as CalculateFadeInVector does it.
TFallOffVector CalculatePartialFadeInVector(float start, float volume, float time, float curve) {
  TFallOffVector out;
  if (time > 0.f) {
    InterpolateFallOff(out, start, time, curve);
    for (int i = 0; i < 5; ++i) {
      out[i].SetY(1.f - (1.f - volume) * out[i].GetY());
    }
  }
  return out;
}

static inline float EvaluateFallOff(const TFallOffVector& curve, float at) {
  for (int i = 1; i < curve.size(); ++i) {
    const CVector2f& b = curve[i];
    if (b.GetX() > at) {
      const CVector2f& a = curve[i - 1];
      const float t = (at - a.GetX()) * FastReciprocalF(b.GetX() - a.GetX());
      return a.GetY() + (b.GetY() - a.GetY()) * t;
    }
  }
  return curve[curve.size() - 1].GetY();
}

float EvaluateFallOffVectorDistance(const TFallOffVector& curve, float distanceSquared) {
  if (curve.size() < 2) {
    return 0.f;
  }
  const CVector2f& last = curve[curve.size() - 1];
  if (last.GetX() * last.GetX() <= distanceSquared) {
    return last.GetY();
  }
  if (curve[0].GetX() * curve[0].GetX() >= distanceSquared) {
    return curve[0].GetY();
  }
  return EvaluateFallOff(curve, CMath::SqrtF(distanceSquared));
}

float EvaluateFallOffVectorTime(const TFallOffVector& curve, float time) {
  if (curve.size() < 2) {
    return 0.f;
  }
  const CVector2f& last = curve[curve.size() - 1];
  if (last.GetX() <= time) {
    return last.GetY();
  }
  if (curve[0].GetX() >= time) {
    return curve[0].GetY();
  }
  return EvaluateFallOff(curve, time);
}

void ComputeEqualPowerCrossfadeGains(float t, float& from, float& to) {
  if (t < skQuietestSample) {
    from = 1.f;
    to = 0.f;
  } else if (t > 1.f - skQuietestSample) {
    from = 0.f;
    to = 1.f;
  } else {
    from = CMath::SqrtF(1.f - t);
    to = CMath::SqrtF(t);
  }
}

void ComputeLinearCrossfadeGains(float t, float& from, float& to) {
  if (t <= 0.f) {
    from = 1.f;
    to = 0.f;
  } else if (t >= 1.f) {
    from = 0.f;
    to = 1.f;
  } else {
    from = 1.f - t;
    to = t;
  }
}

SFilterSettings ConvertFilterString(const rstl::string& text) {
  if (text.length() != 0) {
    const char* const at = text.data();
    const char name[3] = {at[0], at[1], 0};
    if (const char* const found = strstr(skFilterNames, name)) {
      const EFilterType type = EFilterType(int(found - skFilterNames) / 2 + 1);
      if (type != kFT_None) {
        char* rest = const_cast< char* >(at) + 2;
        const uint frequency = uint(strtol(rest, &rest, 10));
        const float q = float(strtod(rest, &rest));
        const float gain = float(strtod(rest, nullptr));
        return SFilterSettings(type, frequency, q, gain);
      }
    }
  }
  return SFilterSettings();
}

SFilterSettings::SFilterSettings(CInputStream& in)
: mType(EFilterType(in.ReadInt8())), mFrequency(0), mQ(0.f), mGain(0.f) {
  switch (mType) {
  case kFT_LowPass:
  case kFT_HighPass:
  case kFT_BandPass:
  case kFT_Notch:
    mFrequency = in.ReadUint32();
    mQ = in.ReadReal32();
    break;
  case kFT_Peak:
    mFrequency = in.ReadUint32();
    mQ = in.ReadReal32();
    mGain = in.ReadReal32();
    break;
  case kFT_LowShelf:
  case kFT_HighShelf:
    mFrequency = in.ReadUint32();
    mGain = in.ReadReal32();
    break;
  case kFT_LowPassOnePole:
    mFrequency = in.ReadUint32();
    break;
  case kFT_None:
  case kFT_DC:
    break;
  default:
    mType = kFT_None;
    break;
  }
}

int SFilterSettings::CombineFilter(const SFilterSettings& other) {
  if (other.mType == kFT_None) {
    return 2;
  }
  if (mType == kFT_None) {
    *this = other;
    return 1;
  }
  if (other.mType == mType) {
    switch (other.mType) {
    case kFT_LowPass:
    case kFT_LowPassOnePole:
      if (mFrequency <= other.mFrequency) {
        return 2;
      }
      break;
    case kFT_HighPass:
      if (mFrequency >= other.mFrequency) {
        return 2;
      }
      break;
    case kFT_LowShelf:
    case kFT_HighShelf:
      if (mGain * other.mGain < 0.f) {
        return 0;
      }
      if (__builtin_fabsf(other.mGain) > __builtin_fabsf(mGain)) {
        break;
      }
      return 2;
    default:
      return 0;
    }
    *this = other;
    return 1;
  }

  float q;
  if (other.mType == kFT_LowPass && mType == kFT_LowPassOnePole) {
    q = other.mQ;
  } else if (other.mType == kFT_LowPassOnePole && mType == kFT_LowPass) {
    q = mQ;
  } else {
    return 0;
  }
  if (__builtin_fabsf(q - skButterworthQ) < 0.001f) {
    if (mFrequency <= other.mFrequency) {
      return 2;
    }
    mFrequency = other.mFrequency;
    return 1;
  }
  return 0;
}

void SFilterSettings::CombineFilterMin(const SFilterSettings& other) {
  if (other.mType == kFT_None) {
    return;
  }
  if (mType == kFT_None) {
    *this = other;
  } else if (other.mType == mType) {
    mFrequency = mFrequency < other.mFrequency ? mFrequency : other.mFrequency;
    mQ = mQ < other.mQ ? mQ : other.mQ;
    mGain = mGain < other.mGain ? mGain : other.mGain;
  }
}

void SFilterSettings::CombineFilterMax(const SFilterSettings& other) {
  if (other.mType == kFT_None) {
    return;
  }
  if (mType == kFT_None) {
    *this = other;
  } else if (other.mType == mType) {
    mFrequency = mFrequency > other.mFrequency ? mFrequency : other.mFrequency;
    mQ = other.mQ < mQ ? mQ : other.mQ;
    mGain = other.mGain < mGain ? mGain : other.mGain;
  }
}

void SFilterSettings::CombineFilterMean(const SFilterSettings& other) {
  if (other.mType == kFT_None) {
    return;
  }
  if (mType == kFT_None) {
    *this = other;
  } else if (other.mType == mType) {
    mFrequency = (mFrequency + other.mFrequency) / 2;
    mQ = (mQ + other.mQ) * 0.5f;
    mGain = (mGain + other.mGain) * 0.5f;
  }
}

bool SFilterSettings::CanRealizeAtSampleRate(uint sampleRate) const {
  return mType != kFT_None && mFrequency * 2 < sampleRate;
}

bool SFilterSettings::ComputeFilter(NAxalBiQuad::SBiQuadFilter& out, uint sampleRate) const {
  switch (mType) {
  case kFT_LowPass:
    return NAxalBiQuad::CalculateLowPassFilter(mFrequency, mQ, sampleRate, out);
  case kFT_HighPass:
    return NAxalBiQuad::CalculateHighPassFilter(mFrequency, mQ, sampleRate, out);
  case kFT_BandPass:
    return NAxalBiQuad::CalculateBandPassFilter(mFrequency, mQ, sampleRate, out);
  case kFT_Notch:
    return NAxalBiQuad::CalculateNotchFilter(mFrequency, mQ, sampleRate, out);
  case kFT_Peak:
    return NAxalBiQuad::CalculatePeakFilter(mFrequency, mQ, mGain, sampleRate, out);
  case kFT_LowShelf:
    return NAxalBiQuad::CalculateLowShelfFilter(mFrequency, mGain, sampleRate, out);
  case kFT_HighShelf:
    return NAxalBiQuad::CalculateHighShelfFilter(mFrequency, mGain, sampleRate, out);
  case kFT_LowPassOnePole:
    return NAxalBiQuad::CalculateLowPassFilter(mFrequency, sampleRate, out);
  case kFT_DC:
    return NAxalBiQuad::CalculateDCFilter(out);
  default:
    out = NAxalBiQuad::SBiQuadFilter();
    return false;
  }
}

bool SFilterSettings::operator==(const SFilterSettings& other) const {
  if (mType != other.mType) {
    return false;
  }
  switch (mType) {
  case kFT_LowPass:
  case kFT_HighPass:
  case kFT_BandPass:
  case kFT_Notch:
    return mFrequency == other.mFrequency && mQ == other.mQ;
  case kFT_Peak:
    return mGain == other.mGain && mFrequency == other.mFrequency && mQ == other.mQ;
  case kFT_LowShelf:
  case kFT_HighShelf:
    return mGain == other.mGain && mFrequency == other.mFrequency;
  case kFT_LowPassOnePole:
    return mFrequency == other.mFrequency;
  default:
    return true;
  }
}

const SFilterSettings& SFilterSettings::NoFilter() { return skNoFilter; }

static inline uint LerpFrequency(uint a, uint b, float t) {
  if (t <= 0.f) {
    return a;
  }
  if (t >= 1.f) {
    return b;
  }
  return uint((float(b) - float(a)) * t + float(a));
}

SFilterSettings SFilterSettings::Interpolate(const SFilterSettings& a, const SFilterSettings& b, float t) {
  if (a.mType == b.mType) {
    return SFilterSettings(a.mType, LerpFrequency(a.mFrequency, b.mFrequency, t), a.mQ + (b.mQ - a.mQ) * t,
                           a.mGain + (b.mGain - a.mGain) * t);
  }
  return t >= 0.5f ? b : a;
}

SFilterSettings SFilterSettings::ComputeFade(float t, uint sampleRate) const {
  if (t >= 1.f || mType == kFT_None) {
    return *this;
  }
  switch (mType) {
  case kFT_LowPass:
    return SFilterSettings(kFT_LowPass, LerpFrequency(sampleRate / 2, mFrequency, t), mQ, mGain);
  case kFT_LowPassOnePole:
    return SFilterSettings(kFT_LowPassOnePole, LerpFrequency(sampleRate / 2, mFrequency, t), mQ, mGain);
  case kFT_HighPass:
    return SFilterSettings(kFT_HighPass, LerpFrequency(100, mFrequency, t), mQ, mGain);
  case kFT_BandPass:
    return SFilterSettings(kFT_BandPass, mFrequency, (mQ - 0.01f) * t + 0.01f, mGain);
  case kFT_Notch:
    return SFilterSettings(kFT_Notch, mFrequency, (mQ - 12.f) * t + 12.f, mGain);
  case kFT_Peak:
  case kFT_LowShelf:
  case kFT_HighShelf:
    return SFilterSettings(mType, mFrequency, mQ, mGain * t);
  default:
    return *this;
  }
}

bool MergeFilterIntoBank(rstl::reserved_vector< SFilterSettings, 4 >& bank, const SFilterSettings& filter) {
  if (filter.mType == kFT_None) {
    return true;
  }
  for (SFilterSettings& item : bank) {
    if (item.CombineFilter(filter) != 0) {
      return true;
    }
  }
  if (bank.size() >= bank.capacity()) {
    return false;
  }
  bank.push_back(filter);
  return true;
}

bool MergeFilterBankIntoBank(rstl::reserved_vector< SFilterSettings, 4 >& bank,
                             const rstl::reserved_vector< SFilterSettings, 4 >& other) {
  bool merged = true;
  for (const SFilterSettings& filter : other) {
    if (!MergeFilterIntoBank(bank, filter)) {
      merged = false;
    }
  }
  return merged;
}

float CalcSemitoneRatio(float semitones) {
  if (semitones > 0.f) {
    return exp2f(semitones * (1.f / 12.f));
  }
  if (semitones < 0.f) {
    return 1.f / exp2f(semitones * -(1.f / 12.f));
  }
  return 1.f;
}

// The last two numbers are no busses.
void StreamOutBusBits(COutputStream& out, const rstl::bitset< 255 >& busses) {
  uchar bits = 0;
  for (uchar i = 0; i < 254; ++i) {
    bits >>= 1;
    if (busses.test(i)) {
      bits |= 0x80;
    }
    if (i % 8 == 7) {
      out.WriteUint8(bits);
      bits = 0;
    }
  }
  out.WriteUint8(bits);
}

void StreamOutBusIds(COutputStream& out, const rstl::bitset< 255 >& busses) {
  out.WriteUint8(uchar(busses.count()));
  for (uchar i = 0; i < 254; ++i) {
    if (busses.test(i)) {
      out.WriteUint8(i);
    }
  }
}

int GetOutputChannels() {
  return RProductionFlags::gAudioOutputChannels < GetMixChannels() ? RProductionFlags::gAudioOutputChannels
                                                                   : GetMixChannels();
}

int GetMixChannels() { return 6; }

SParsedLabelData::SParsedLabelData(CInputStream& in)
: mTime(in.ReadReal32()), mType(EType(in.ReadUint32())), mTempo(in.ReadReal32()), mValue(in.ReadUint32()) {}

SPCMFormatInfo::SPCMFormatInfo(CInputStream& in)
: mLoopStart(0), mLoopEnd(0), mSampleRate(in.ReadUint16()), mBitsPerSample(in.ReadUint8()), mLooped(false) {}

void SPCMFormatInfo::ReadLoopData(CInputStream& in) {
  mLooped = true;
  mLoopStart = in.ReadUint32();
  mLoopEnd = in.ReadUint32();
}

CSampleEnvelopeData::CSampleEnvelopeData(CInputStream& in) : mWindowSize(in.ReadUint32()) {
  in.ReadUint8(); // the version, perhaps
  const uint count = in.ReadUint32();
  mValues.reserve(count);
  for (uint i = 0; i < count; ++i) {
    // Half decibels from -96 up.
    mValues.push_back(ConvertDbToScale(float(int(in.ReadUint8()) - 0xc0) * 0.5f));
  }
}

float CSampleEnvelopeData::GetSampleValue(uint sample) const {
  if (mWindowSize != 0) {
    return GetWindowValue(sample / mWindowSize);
  }
  return skQuietestSample;
}

float CSampleEnvelopeData::GetWindowValue(uint window) const {
  if (mWindowSize != 0 && window < uint(mValues.size())) {
    return mValues[window];
  }
  return skQuietestSample;
}

SRASHeader3::SRASHeader3(CInputStream& in)
: mChunkSize(in.ReadUint32())
, mChunkCount(in.ReadUint32())
, mChunkSamples(in.ReadUint32())
, mFirstSample(in.ReadUint32())
, mEndSample(in.ReadUint32())
, mLoopStartChunk(in.ReadUint32())
, mLoopStartSample(in.ReadUint32())
, mLoopEndChunk(in.ReadUint32())
, mLoopEndSample(in.ReadUint32())
, mDataOffset(0)
, mLooped(mLoopEndSample != 0 || mLoopEndChunk != 0) {
  if (!mLooped) {
    mLoopStartChunk = 0;
    mLoopStartSample = mFirstSample;
    mLoopEndChunk = mChunkCount - 1;
    mLoopEndSample = mEndSample;
  }
}

} // namespace NAxal
