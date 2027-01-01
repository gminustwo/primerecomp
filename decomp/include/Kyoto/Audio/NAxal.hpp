#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "rstl/bitset.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;
class COutputStream;

namespace NAxalBiQuad {
struct SBiQuadFilter;
}

// Axal is the game's own sound engine, on top of the console's renderer.
namespace NAxal {

// The names come from the letters text settings use: LP, HP, BP, NT, PK, LS, HS, LC, DC.
enum EFilterType : int {
  kFT_None = -1,
  kFT_LowPass = 1,
  kFT_HighPass,
  kFT_BandPass,
  kFT_Notch,
  kFT_Peak,
  kFT_LowShelf,
  kFT_HighShelf,
  kFT_LowPassOnePole,
  kFT_DC,
};

struct SFilterSettings {
  inline SFilterSettings() : mType(kFT_None), mFrequency(0), mQ(0.f), mGain(0.f) {}
  constexpr SFilterSettings(EFilterType type, uint frequency, float q, float gain)
  : mType(type), mFrequency(frequency), mQ(q), mGain(gain) {}
  explicit SFilterSettings(CInputStream& in);

  // 0 when the two don't go together, 1 when this one changed, 2 when it stayed as it is.
  int CombineFilter(const SFilterSettings& other);
  void CombineFilterMin(const SFilterSettings& other);
  void CombineFilterMax(const SFilterSettings& other);
  void CombineFilterMean(const SFilterSettings& other);
  bool CanRealizeAtSampleRate(uint sampleRate) const;
  bool ComputeFilter(NAxalBiQuad::SBiQuadFilter& out, uint sampleRate) const;
  bool operator==(const SFilterSettings& other) const;
  static const SFilterSettings& NoFilter();
  static SFilterSettings Interpolate(const SFilterSettings& a, const SFilterSettings& b, float t);
  // Something between a filter that does nothing (0) and this one (1).
  SFilterSettings ComputeFade(float t, uint sampleRate) const;

  EFilterType mType;
  uint mFrequency;
  float mQ;
  float mGain; // in dB
};
CHECK_SIZEOF(SFilterSettings, 0x10);

struct SPCMFormatInfo {
  inline SPCMFormatInfo() : mLoopStart(0), mLoopEnd(0), mSampleRate(0), mBitsPerSample(0), mLooped(false) {}
  explicit SPCMFormatInfo(CInputStream& in);

  void ReadLoopData(CInputStream& in);

  uint mLoopStart; // in samples
  uint mLoopEnd;
  uint mSampleRate;
  uchar mBitsPerSample;
  bool mLooped;
};
CHECK_SIZEOF(SPCMFormatInfo, 0x10);

struct SParsedLabelData {
  explicit SParsedLabelData(CInputStream& in);

  // The names are guesses.
  enum EType : uint {
    kT_Marker,
    kT_Tempo,
    kT_BeatsPerMeasure,
    kT_MeasuresPerPhrase,
  };

  float mTime; // in seconds
  EType mType;
  float mTempo;
  uint mValue; // for all but the tempo
};
CHECK_SIZEOF(SParsedLabelData, 0x10);

// How loud a sound is over time: one value for so many samples.
class CSampleEnvelopeData {
public:
  inline CSampleEnvelopeData() : mWindowSize(0) {}
  explicit CSampleEnvelopeData(CInputStream& in);

  float GetSampleValue(uint sample) const;
  float GetWindowValue(uint window) const;

  inline uint GetWindowSize() const { return mWindowSize; }
  inline bool IsEmpty() const { return mValues.empty(); }

private:
  uint mWindowSize;
  rstl::vector< float > mValues;
};
CHECK_SIZEOF(CSampleEnvelopeData, 0x18);

// At the start of a streamed sound. The names are guesses.
struct SRASHeader3 {
  explicit SRASHeader3(CInputStream& in);

  uint mChunkSize; // in bytes, for all channels
  uint mChunkCount;
  uint mChunkSamples;
  uint mFirstSample; // in the first chunk
  uint mEndSample;   // in the last one
  uint mLoopStartChunk;
  uint mLoopStartSample; // in that chunk, as the next one
  uint mLoopEndChunk;
  uint mLoopEndSample;
  ulong mDataOffset; // in the file
  bool mLooped;
};
CHECK_SIZEOF(SRASHeader3, 0x38);

typedef rstl::reserved_vector< CVector2f, 5 > TFallOffVector; // distance or time, volume; the name is a guess

uint GetMaximumFilterFrequency();
uint GetSampleRate();
float ConvertMIDICCToDb(uchar value);
float ConvertMIDICCToScale(uchar value);
float ConvertMIDIBendToNormalized(int bend);
float ConvertDbToSaturatedScale(float db);
float ConvertDbToScale(float db);
float ConvertScaleToDb(float scale);
float LogFadeDb(float db, float t);
float LogFadeRelativeDb(float db, float t);
float ConvertCentsToFrequencyMultiplier(float cents);

// The curve goes from -1 (late) over 0 to 1 (early).
TFallOffVector CalculateFallOffVector(float min, float max, float curve);
TFallOffVector CalculateFadeInVector(float time, float curve);
TFallOffVector CalculateFadeOutVector(float time, float curve);
TFallOffVector CalculatePartialFadeOutVector(float start, float volume, float time, float curve);
TFallOffVector CalculatePartialFadeInVector(float start, float volume, float time, float curve);
float EvaluateFallOffVectorDistance(const TFallOffVector& curve, float distanceSquared);
float EvaluateFallOffVectorTime(const TFallOffVector& curve, float time);
void ComputeEqualPowerCrossfadeGains(float t, float& from, float& to);
void ComputeLinearCrossfadeGains(float t, float& from, float& to);

SFilterSettings ConvertFilterString(const rstl::string& text);
// False when the bank is full.
bool MergeFilterIntoBank(rstl::reserved_vector< SFilterSettings, 4 >& bank, const SFilterSettings& filter);
bool MergeFilterBankIntoBank(rstl::reserved_vector< SFilterSettings, 4 >& bank,
                             const rstl::reserved_vector< SFilterSettings, 4 >& other);
float CalcSemitoneRatio(float semitones);
void StreamOutBusBits(COutputStream& out, const rstl::bitset< 255 >& busses);
void StreamOutBusIds(COutputStream& out, const rstl::bitset< 255 >& busses);
int GetOutputChannels();
int GetMixChannels();

} // namespace NAxal
