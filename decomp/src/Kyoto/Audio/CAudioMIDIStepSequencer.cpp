#include "Kyoto/Audio/CAudioMIDIStepSequencer.hpp"

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"

static inline CMIDIEvent GetEvent(const CAudioMIDI::CChannelMessage& message) {
  return CMIDIEvent::FromChannelMessage(message.GetPulse(), message, 0.f);
}

void CAudioMIDIStepSequencer::SetMIDIResource(IObjectStore* store, const CObjectTag& tag) {
  if (!(tag == CObjectTag::Invalid()) && !(tag.GetId() == CObjectId::Invalid()) && store != nullptr) {
    mMIDI.assign(TCachedToken< CAudioMIDI >(store->GetObj(tag)));
    mMIDI->Lock();
  } else {
    mMIDI.clear();
  }
}

void CAudioMIDIStepSequencer::ClearMIDIResource() { mMIDI.clear(); }

CObjectTag CAudioMIDIStepSequencer::GetMIDITag() const {
  return IsLoaded() && mMIDI->HasReference() ? mMIDI->GetObjectTag() : CObjectTag::Invalid();
}

bool CAudioMIDIStepSequencer::IsLoaded() const { return mMIDI.valid() && mMIDI->TryToCache(); }

void CAudioMIDIStepSequencer::Rewind() {
  mStep = 0;
  mPulse = 0;
}

void CAudioMIDIStepSequencer::SetPosition(uint step, EMIDIStepSize size) {
  if (IsLoaded()) {
    mStep = step;
    mPulse = step * mMIDI->GetLast()->GetPulsesPerStep(size);
  }
}

rstl::memory_array< const CAudioMIDI::CChannelMessage > CAudioMIDIStepSequencer::StepChannelInternal(EMIDIStepSize size) {
  if (!IsLoaded()) {
    return rstl::memory_array< const CAudioMIDI::CChannelMessage >();
  }
  const CAudioMIDI& midi = *mMIDI->GetLast();
  const uint next = ++mStep * midi.GetPulsesPerStep(size);
  const rstl::memory_array< const CAudioMIDI::CChannelMessage > messages =
      midi.GetChannelMessagesBetween(mPulse, next - 1);
  mPulse = next;
  return messages;
}

uint CAudioMIDIStepSequencer::StepChannelMessages(rstl::vector< CMIDIEvent >& events, EMIDIStepSize size) {
  const rstl::memory_array< const CAudioMIDI::CChannelMessage > messages = StepChannelInternal(size);
  events.clear();
  events.reserve(messages.size());
  for (const CAudioMIDI::CChannelMessage& message : messages) {
    events.push_back(GetEvent(message));
  }
  return mStep;
}

uint CAudioMIDIStepSequencer::StepChannelMessages(TSignalR< void, const CMIDIEvent& >& signal, EMIDIStepSize size) {
  for (const CAudioMIDI::CChannelMessage& message : StepChannelInternal(size)) {
    signal.Send(GetEvent(message));
  }
  return mStep;
}

uint CAudioMIDIStepSequencer::StepChannelMessages(TFunctorR< void, const CMIDIEvent& >& callback, EMIDIStepSize size) {
  for (const CAudioMIDI::CChannelMessage& message : StepChannelInternal(size)) {
    callback(GetEvent(message));
  }
  return mStep;
}

uint CAudioMIDIStepSequencer::StepChannelMessages(void* context, TFunctorR< void, void*, const CMIDIEvent& >& callback,
                                                  EMIDIStepSize size) {
  for (const CAudioMIDI::CChannelMessage& message : StepChannelInternal(size)) {
    callback(context, GetEvent(message));
  }
  return mStep;
}

bool CAudioMIDIStepSequencer::EndOfSequence() const {
  return IsLoaded() && mPulse >= mMIDI->GetLast()->GetPulseCount();
}
