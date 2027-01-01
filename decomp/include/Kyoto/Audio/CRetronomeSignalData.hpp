#pragma once

#include "rstl/TSignal.hpp"
#include "rstl/auto_ptr.hpp"
#include "types.h"

namespace NAxal {

// What the retronome tells about the music that plays. The names are guesses.
enum EEventType : int {
  kET_Marker, // comes with a number
  kET_Beat,
  kET_Measure,
  kET_Phrase,
  kET_TempoEnd,
  kET_MeasureEnd,
  kET_PhraseEnd,
  kET_TempoStart,
  kET_MeasureStart,
  kET_PhraseStart,
  kET_TempoChange,
  kET_MeasureChange,
  kET_PhraseChange,
  kET_HalfBeat,
  kET_QuarterBeat,
  kET_EighthBeat,
  kET_Synchronize,
};

struct SRetronomeBeatSettings {
  inline SRetronomeBeatSettings()
  : mTempo(0.f), mBeatsPerMeasure(0), mMeasuresPerPhrase(0) {}

  float mTempo; // in beats per minute
  uint mBeatsPerMeasure;
  uint mMeasuresPerPhrase;
};
CHECK_SIZEOF(SRetronomeBeatSettings, 0xc);

} // namespace NAxal

typedef TFunctorR< void, NAxal::EEventType, uint, const NAxal::SRetronomeBeatSettings& > FRetronomeCallback;
typedef TSignalR< void, NAxal::EEventType, uint, const NAxal::SRetronomeBeatSettings& > CRetronomeSignal;

// Those who listen to the beat of a voice with the same offset and for the same events.
class CRetronomeSignalData {
public:
  inline CRetronomeSignalData()
  : mOffset(0.f), mEvents(0), mLastLabelTime(0.f), mNextLabel(0), mSynchronized(false), mWrapped(false), mLastFrames() {}
  CRetronomeSignalData(const CRetronomeSignalData& other) = default;
  ~CRetronomeSignalData();

  void Emit(NAxal::EEventType event, uint value);

  rstl::auto_ptr< CRetronomeSignal > mSignal;
  float mOffset; // in seconds
  ulong mEvents; // a bit for each type, but only those that come often are checked
  NAxal::SRetronomeBeatSettings mBeat;
  float mLastLabelTime;
  uint mNextLabel;
  bool mSynchronized;
  bool mWrapped;
  // When the beat events were last sent: those too close to each other are left out.
  uint mLastFrames[6];
};
CHECK_SIZEOF(CRetronomeSignalData, 0x50);
CHECK_OFFSETOF(CRetronomeSignalData, mBeat, 0x20);
CHECK_OFFSETOF(CRetronomeSignalData, mLastFrames, 0x38);
