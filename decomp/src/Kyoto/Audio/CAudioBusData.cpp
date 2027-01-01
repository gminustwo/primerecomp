#include "Kyoto/Audio/CAudioBusData.hpp"

#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/algorithm.hpp"

static inline NAxal::SFilterSettings MakeLowPass(int frequency) {
  const int highest = static_cast< int >(NAxal::GetMaximumFilterFrequency()) / 2;
  // As if there were none when it lets everything through.
  const int clamped = frequency < highest && frequency >= 0 ? rstl::max_val(frequency, 200) : -1;
  return NAxal::SFilterSettings(clamped != -1 ? NAxal::kFT_LowPassOnePole : NAxal::kFT_None, clamped != -1 ? clamped : 0,
                                0.f, 0.f);
}

CAudioBusData::CAudioBusData(CInputStream& in)
: mVolume(in.ReadReal32())
, mEffectSend(in.ReadReal32())
, mClampedVolume(in.ReadReal32())
, mPriority(in.ReadReal32())
, mPitchScale(in.ReadReal32())
, mSurroundSend(in.ReadReal32())
, x18_(in.ReadReal32())
, mPitch(in.ReadInt16())
, mRandomPitch(in.ReadInt16())
, mFilter(MakeLowPass(in.ReadInt16())) {}

void CAudioBusData::MergeData(const CAudioBusData& other) {
  MergeValues(other);
  mFilter.CombineFilter(other.mFilter);
}
