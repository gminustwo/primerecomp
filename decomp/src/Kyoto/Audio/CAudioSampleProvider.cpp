#include "Kyoto/Audio/CAudioSampleProvider.hpp"

#include "Kyoto/Audio/CAxalVoice.hpp"
#include "Kyoto/Audio/CStreamingAudioProvider.hpp"
#include "nn/audio.hpp"
#include "rstl/algorithm.hpp"

rstl::single_ptr< ISampleDataProvider > CreateTokenSampleProvider(const CToken& sample) {
  const TLockedToken< IAudioSampleData > data(sample);
  if (CAudioSample::CastToConstPtr(*data) == nullptr) {
    return rstl::single_ptr< ISampleDataProvider >();
  }
  TLockedToken< CAudioSample > token(sample);
  if (token->GetIsStreamed()) {
    return rstl::single_ptr< ISampleDataProvider >(NEW CStreamingAudioProvider(token));
  }
  return rstl::single_ptr< ISampleDataProvider >(NEW CAudioSampleProvider(token));
}

CAudioSampleProvider::CAudioSampleProvider(TLockedToken< CAudioSample >& sample)
: CAudioSampleTokenProvider(sample), mNextPart(kP_None), mRepeatsLoop(false), mLoop(false), mStart(0) {}

CAudioSampleProvider::~CAudioSampleProvider() {}

void CAudioSampleProvider::PlayOnVoice(CAxalVoice& voice, float startTime, bool loop) {
  mLoop = loop;
  const CAudioSample* const sample = GetAudioSample();
  voice.mSampleRate = sample->GetSampleRate();
  voice.mLabels = sample->GetLabels();
  voice.mEnvelope = sample->GetEnvelope();
  voice.mStartSample = sample->GetSampleAtTime(startTime);
  voice.mLooping = mLoop;
  voice.mLoopStart = voice.CalculateTime(sample->GetLoopStart());
  voice.mLoopEnd = voice.CalculateTime(sample->GetLoopEnd());
  voice.mDuration = sample->GetDuration();
  for (const NAxal::SSampleDataDescriptor& channel : sample->GetDescriptors()) {
    voice.mDecoderParameters.push_back(channel.mHeader);
  }
  SetPlayTime(startTime);
}

void CAudioSampleProvider::SetPlayTime(float time) {
  const CAudioSample* const sample = GetAudioSample();
  mStart = rstl::max_val(int(sample->GetSampleAtTime(time)), 0);
  if (!mLoop) {
    mNextPart = mStart < sample->GetNumSamples() ? kP_ToEnd : kP_Over;
    return;
  }
  const uint loopStart = sample->GetLoopStart();
  if (mStart < loopStart) {
    mNextPart = kP_ToLoop;
    return;
  }
  const uint loopEnd = sample->GetLoopEnd();
  if (mStart > loopEnd) {
    mStart = (mStart - loopStart) % (loopEnd - loopStart) + loopStart;
  }
  mNextPart = mStart == loopStart ? kP_Loop : kP_RestOfLoop;
}

bool CAudioSampleProvider::HasMoreData() const { return mNextPart != kP_Over; }

bool CAudioSampleProvider::IsSoundOver() const { return mNextPart == kP_Over; }

bool CAudioSampleProvider::IsProviderBusy() const { return false; }

uint CAudioSampleProvider::GetCommands(NAxal::SPlayCommand* out) {
  const CAudioSample* const sample = GetAudioSample();
  uint start;
  uint end;
  bool loop = false;
  bool last = false;
  switch (mNextPart) {
  case kP_ToLoop:
    start = mStart;
    end = sample->GetLoopStart();
    mNextPart = kP_Loop;
    break;
  case kP_RestOfLoop:
    start = mStart;
    end = sample->GetLoopEnd();
    mNextPart = kP_Loop;
    break;
  case kP_Loop:
    start = sample->GetLoopStart();
    end = sample->GetLoopEnd();
    if (!mRepeatsLoop) {
      loop = true;
      mNextPart = kP_Over;
    }
    break;
  case kP_AfterLoop:
    start = sample->GetLoopEnd();
    end = sample->GetNumSamples();
    last = true;
    mNextPart = kP_Over;
    break;
  case kP_ToEnd:
    start = mStart;
    end = sample->GetNumSamples();
    last = true;
    mNextPart = kP_Over;
    break;
  default:
    return 0;
  }

  const uint channels = sample->GetHeader().GetChannelInfo().mCount;
  const void* context = nullptr;
  ulong contextSize = 0;
  for (uint i = 0; i < channels; ++i) {
    const NAxal::SSampleDataDescriptor& channel = sample->GetDescriptors()[i];
    if (channel.mDataFormat == NAxal::kDF_Adpcm) {
      context = static_cast< const uchar* >(channel.mHeader) + 0x40;
      contextSize = 6;
    }
    out[i].mData = channel.mData;
    out[i].mSize = channel.mSize;
    out[i].mStart = start;
    out[i].mEnd = end;
    out[i].mLoop = loop;
    out[i].mEndOfStream = last;
    out[i].mContext = context;
    out[i].mContextSize = contextSize;
    out[i].mChannel = i;
  }
  return channels;
}

void CAudioSampleProvider::StopLooping() {
  mLoop = false;
  if (mNextPart == kP_Loop) {
    const CAudioSample* const sample = GetAudioSample();
    mNextPart = sample->HasLoopData() && sample->GetLoopEnd() < sample->GetNumSamples() ? kP_AfterLoop : kP_Over;
  } else if (mNextPart == kP_ToLoop) {
    mNextPart = kP_ToEnd;
    mStart = GetAudioSample()->GetLoopStart();
  }
}

void CAudioSampleProvider::StopSound() { mNextPart = kP_Over; }

uint CAudioSampleProvider::GetWrappedSample(long sample) const {
  const CAudioSample* const data = GetAudioSample();
  if (!mLoop) {
    return sample > long(data->GetNumSamples()) ? data->GetNumSamples() : uint(sample);
  }
  const uint loopEnd = data->GetLoopEnd();
  if (sample > long(loopEnd)) {
    const uint loopStart = data->GetLoopStart();
    sample = loopStart + uint((sample - long(loopStart)) % long(ulong(loopEnd - loopStart)));
  }
  return uint(sample);
}
