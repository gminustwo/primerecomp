#include "Kyoto/Audio/CAudioSampleBankEntry.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Streams/CInputStream.hpp"

CAudioSampleBankEntry::CAudioSampleBankEntry(CInputStream& in, CObjectId requester, IObjectStore& store) {
  const CObjectId id(in);
  mSoundEffect = TCachedToken< CAudioSoundEffect >(
      store.GetObj(CObjectTag(CAudioSoundEffect::ResType(), id, requester, nullptr)));
  mRootKey = in.Get< uchar >();
  mFirstKey = in.Get< uchar >();
  mLastKey = in.Get< uchar >();
  mFirstVelocity = in.Get< uchar >();
  mLastVelocity = in.Get< uchar >();
  mFixedPitch = in.Get< bool >();
  mVolumePerVelocity = in.Get< float >();
  mSoundEffect->Lock();
  mSoundEffect->TryCache();
}

CAudioSampleBankEntry::CAudioSampleBankEntry()
: mRootKey(0xff)
, mFirstKey(0xff)
, mLastKey(0xff)
, mFirstVelocity(0xff)
, mLastVelocity(0xff)
, mFixedPitch(false)
, mVolumePerVelocity(0.f) {}

CAudioSampleBankEntry::~CAudioSampleBankEntry() {}

CAudioSoundEffect* CAudioSampleBankEntry::GetSoundEffect() const {
  if (!mSoundEffect.valid()) {
    return nullptr;
  }
  return const_cast< TCachedToken< CAudioSoundEffect >& >(*mSoundEffect).TryCache();
}

bool CAudioSampleBankEntry::ContainsNote(const CAudioMIDI::SNote& note) const {
  return note.mKey >= mFirstKey && note.mKey <= mLastKey;
}

bool CAudioSampleBankEntry::ContainsVelocity(const CAudioMIDI::SNote& note) const {
  return note.mVelocity >= mFirstVelocity && note.mVelocity <= mLastVelocity;
}

float CAudioSampleBankEntry::GetPitchShift(const CAudioMIDI::SNote& note, float semitones) const {
  if (mFixedPitch) {
    return 1.f;
  }
  return NAxal::CalcSemitoneRatio(float(int(note.mKey) - int(mRootKey)) + semitones);
}

float CAudioSampleBankEntry::GetVolume(const CAudioMIDI::SNote& note) const {
  // The game takes the key here, not the velocity.
  return mVolumePerVelocity * float(int(note.mKey) - int(mLastVelocity)) + 1.f;
}
