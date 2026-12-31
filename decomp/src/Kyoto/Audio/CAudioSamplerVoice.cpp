#include "Kyoto/Audio/CAudioSamplerVoice.hpp"

#include "Kyoto/Audio/CAudioSampleBankEntry.hpp"
#include "Kyoto/Audio/NAxal.hpp"

CAudioSamplerVoice::CAudioSamplerVoice()
: x4_(0), x8_(0), mVolume(1.f), mPitch(0.f), mFadeOutTime(-1.f), mFadeOutCurve(0.f), mRootKey(0) {}

CAudioSamplerVoice::CAudioSamplerVoice(const CAudioHandle& handle, const CAudioMIDI::SNote& note,
                                       const CAudioSampleBankEntry& entry, float pitch, uint x4, uint x8)
: mNote(note)
, x4_(x4)
, x8_(x8)
, mVolume(entry.GetVolume(note))
, mPitch(pitch)
, mFadeOutTime(-1.f)
, mFadeOutCurve(0.f)
, mRootKey(entry.GetRootKey())
, mHandle(handle) {}

CAudioSamplerVoice::~CAudioSamplerVoice() {
  if (mHandle.IsValid()) {
    if (mHandle.IsPlaying()) {
      mHandle.ForceStop();
    }
    mHandle.SetNull();
  }
}

void CAudioSamplerVoice::Dampen() {
  if (mFadeOutTime > 0.f) {
    mHandle.SetFadeOutTime(mFadeOutTime, mFadeOutCurve);
  }
}

void CAudioSamplerVoice::SetNull() {
  mHandle.SetNull();
  mNote = CAudioMIDI::SNote();
}

void CAudioSamplerVoice::SetPitchBend(float semitones) {
  mHandle.SetPitchShift(NAxal::CalcSemitoneRatio(mPitch + float(int(mNote.mKey) - mRootKey) + semitones));
}
