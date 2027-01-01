#pragma once

#include "Kyoto/Audio/CAudioMIDI.hpp"
#include "Kyoto/Audio/CAudioMIDITimeline.hpp"
#include "Kyoto/Audio/CMIDIEvent.hpp"
#include "Kyoto/CToken.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CObjectTag;
class IObjectStore;

// Plays a song along a timeline, which others may use as well.
class CAudioMIDITimelineSequencer {
public:
  // The names are guesses.
  enum ELoopMode {
    kLM_None,
    kLM_Restart, // from its first pulse
    kLM_Continue,
  };

  CAudioMIDITimelineSequencer();
  CAudioMIDITimelineSequencer(float offset, rstl::ncrc_ptr< CAudioMIDITimeline > timeline);

  void SetMIDIResource(IObjectStore* store, const CObjectTag& tag);
  CObjectTag GetMIDITag() const;
  float GetSequenceTime() const;
  void StartAtBeat(float time, ESequenceRhythm rhythm);
  void StartAtTime(float time);
  void SetPosition(float time);
  void AdvanceToTime(float time, void* context, const TFunctorR< void, void*, const CMIDIEvent& >& callback);
  void AdvanceToTime(float time, rstl::vector< CMIDIEvent >& events);
  bool EndOfSequence() const;
  bool Active() const;
  CMIDIEvent GetLastEvent(uint channel, CMIDIEvent::EType type) const;

  // The game inlines these; the names are guesses.
  inline float GetOffset() const { return mOffset; }
  inline void SetLoopMode(ELoopMode mode) { mLoopMode = mode; }

private:
  // The names are guesses.
  enum EAdvanced { kA_NoResource, kA_Playing, kA_Looped, kA_Ended };
  typedef rstl::memory_array< const CAudioMIDI::CChannelMessage > TMessages;

  uint FindPulseForTime(float time);
  EAdvanced AdvanceInternal(uint pulse, TMessages& messages);
  template < typename Reserve, typename Send >
  inline void AdvanceAndSend(float time, Reserve reserve, Send send);

protected:
  rstl::optional_object< TLockedToken< CAudioMIDI > > mMIDI;
  rstl::ncrc_ptr< CAudioMIDITimeline > mTimeline;
  ELoopMode mLoopMode;
  float mOffset;
  float mStartTime;
  float mTime;
  uint mPulse;
};
CHECK_SIZEOF(CAudioMIDITimelineSequencer, 0x48);
