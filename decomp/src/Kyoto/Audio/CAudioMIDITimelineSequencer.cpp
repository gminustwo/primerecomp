#include "Kyoto/Audio/CAudioMIDITimelineSequencer.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"

CAudioMIDITimelineSequencer::CAudioMIDITimelineSequencer()
: mLoopMode(kLM_None), mOffset(0.f), mStartTime(0.f), mTime(0.f), mPulse(0) {}

CAudioMIDITimelineSequencer::CAudioMIDITimelineSequencer(float offset, rstl::ncrc_ptr< CAudioMIDITimeline > timeline)
: mTimeline(timeline), mLoopMode(kLM_None), mOffset(offset), mStartTime(0.f), mTime(0.f), mPulse(0) {}

void CAudioMIDITimelineSequencer::SetMIDIResource(IObjectStore* store, const CObjectTag& tag) {
  if (!(tag == CObjectTag::Invalid()) && !(tag.GetId() == CObjectId::Invalid()) && store != nullptr) {
    mMIDI.assign(TLockedToken< CAudioMIDI >(store->GetObj(tag)));
    mPulse = FindPulseForTime(mTime);
  } else {
    mMIDI.clear();
  }
}

uint CAudioMIDITimelineSequencer::FindPulseForTime(float time) {
  if (mMIDI.valid() && mTimeline.get() != nullptr) {
    return mTimeline->PulseFromTime(time, ***mMIDI, mStartTime + mOffset);
  }
  return 0;
}

CObjectTag CAudioMIDITimelineSequencer::GetMIDITag() const {
  return mMIDI.valid() ? mMIDI->GetObjectTag() : CObjectTag::Invalid();
}

float CAudioMIDITimelineSequencer::GetSequenceTime() const {
  const float time = mTime - mStartTime;
  return time <= 0.f ? 0.f : time;
}

void CAudioMIDITimelineSequencer::StartAtBeat(float time, ESequenceRhythm rhythm) {
  mTime = time;
  mStartTime = mTimeline->NextBeatTime(time, rhythm);
  mPulse = 0;
}

void CAudioMIDITimelineSequencer::StartAtTime(float time) {
  mTime = time;
  mStartTime = time;
  mPulse = 0;
}

void CAudioMIDITimelineSequencer::SetPosition(float time) {
  mTime = time;
  mPulse = FindPulseForTime(time);
}

CAudioMIDITimelineSequencer::EAdvanced CAudioMIDITimelineSequencer::AdvanceInternal(uint pulse, TMessages& messages) {
  if (!mMIDI.valid()) {
    messages = TMessages();
    mPulse = pulse;
    return kA_NoResource;
  }
  const CAudioMIDI& midi = ***mMIDI;
  if (mLoopMode != kLM_None) {
    pulse %= midi.GetPulseCount();
  }
  if (pulse == mPulse) {
    messages = TMessages();
    return kA_Playing;
  }
  if (pulse > mPulse) {
    messages = midi.GetChannelMessagesBetween(mPulse, pulse - 1);
    mPulse = pulse;
    return pulse >= midi.GetPulseCount() ? kA_Ended : kA_Playing;
  }
  messages = TMessages();
  if (mLoopMode == kLM_Restart) {
    mPulse = 0;
    return kA_Looped;
  }
  mPulse = pulse;
  return kA_Playing;
}

template < typename Reserve, typename Send >
inline void CAudioMIDITimelineSequencer::AdvanceAndSend(float time, Reserve reserve, Send send) {
  const uint pulse = FindPulseForTime(time);
  const bool consistent = mTimeline->IsTempoConsistent(mTime, time);
  EAdvanced advanced;
  do {
    uint last = mPulse;
    TMessages messages;
    advanced = AdvanceInternal(pulse, messages);
    if (messages.size() != 0) {
      const float beatDuration = mTimeline->GetMapForTime(mTime).mBeatDuration;
      reserve(messages.size());
      // A beat's length for each pulse: the game has it so.
      float eventTime = 0.f;
      if (consistent) {
        for (const CAudioMIDI::CChannelMessage& message : messages) {
          send(CMIDIEvent::FromChannelMessage(message.GetPulse(), message, eventTime));
          if (message.GetPulse() > last) {
            eventTime += beatDuration * float(message.GetPulse() - last);
            last = message.GetPulse();
          }
        }
      } else {
        for (const CAudioMIDI::CChannelMessage& message : messages) {
          send(CMIDIEvent::FromChannelMessage(message.GetPulse(), message, eventTime));
          if (message.GetPulse() > last) {
            const float duration = mTimeline->GetMapForTime(eventTime + mTime).mBeatDuration;
            eventTime += duration * float(message.GetPulse() - last);
            last = message.GetPulse();
          }
        }
      }
    }
    if (advanced == kA_Ended) {
      reserve(1);
      send(CMIDIEvent::FromSystemEvent(mPulse, kSSE_Stopped, time, 0));
    } else if (advanced == kA_Looped) {
      reserve(1);
      send(CMIDIEvent::FromSystemEvent(mPulse, kSSE_Looped, time, 0));
    }
  } while (advanced == kA_Looped);
  mTime = time;
}

void CAudioMIDITimelineSequencer::AdvanceToTime(float time, void* context,
                                                const TFunctorR< void, void*, const CMIDIEvent& >& callback) {
  AdvanceAndSend(
      time, [](ulong count) {}, [&](const CMIDIEvent& event) { callback(context, event); });
}

void CAudioMIDITimelineSequencer::AdvanceToTime(float time, rstl::vector< CMIDIEvent >& events) {
  events.clear();
  AdvanceAndSend(
      time, [&](ulong count) { events.reserve_back(count); }, [&](const CMIDIEvent& event) { events.push_back(event); });
}

bool CAudioMIDITimelineSequencer::EndOfSequence() const {
  return mMIDI.valid() && mPulse >= (**mMIDI)->GetPulseCount();
}

// Even without a song.
bool CAudioMIDITimelineSequencer::Active() const {
  return mStartTime + mTime >= 0.f && (!mMIDI.valid() || mPulse < (**mMIDI)->GetPulseCount());
}

CMIDIEvent CAudioMIDITimelineSequencer::GetLastEvent(uint channel, CMIDIEvent::EType type) const {
  if (mMIDI.valid()) {
    const TMessages messages = (**mMIDI)->GetChannelMessagesBetween(0, mPulse);
    for (long i = messages.size() - 1; i >= 0; --i) {
      const CAudioMIDI::CChannelMessage& message = messages[i];
      if (message.GetChannel() == int(channel)) {
        const CMIDIEvent event = CMIDIEvent::FromChannelMessage(message.GetPulse(), message, 0.f);
        if (event.GetType() == type) {
          return event;
        }
      }
    }
  }
  return CMIDIEvent(CMIDIEvent::kT_None);
}
