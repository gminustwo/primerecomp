#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/Audio/CAxalHandle.hpp"
#include "Kyoto/Audio/CRetronomeSignalData.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CStateManager;

// Notes what the beat of a sound tells while the audio runs, and passes it on once a frame. The listeners stay when the
// sound changes. The names of the fields are guesses.
class CRetronomeRecorder {
public:
  struct SRecorderSignalData {
    inline SRecorderSignalData(float offset, ulong eventTypes)
    : mOffset(offset), mEventTypes(eventTypes), mMarkers(0), mEvents(0) {}

    void RetronomeEventCallback(NAxal::EEventType event, uint value, const NAxal::SRetronomeBeatSettings& beat);

    rstl::auto_ptr< CRetronomeSignal > mSignal;
    float mOffset;
    ulong mEventTypes;
    rstl::single_ptr< ISlot > mConnection;
    ulong mMarkers; // a bit for each marker that came since the last frame
    ulong mEvents;  // a bit for each of the other events
    NAxal::SRetronomeBeatSettings x38_; // only a guess
    NAxal::SRetronomeBeatSettings mBeat;
  };
  CHECK_SIZEOF(SRecorderSignalData, 0x50);

  CRetronomeRecorder();

  void ListenToAxalHandle(CAxalHandle& handle);
  void ListenToAudioHandle(CAudioHandle& handle);
  void StopListening();
  void Update(CStateManager& mgr);
  rstl::single_ptr< ISlot > ConnectListener(FRetronomeCallback callback, float offset, ulong eventTypes);

  // The game inlines it; the name is a guess.
  inline bool HasListeners() const { return !mSignals.empty(); }

private:
  rstl::list< SRecorderSignalData > mSignals;
  CAudioHandle mAudioHandle;
  CAxalHandle mAxalHandle;
};
CHECK_SIZEOF(CRetronomeRecorder, 0x40);
