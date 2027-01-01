#include "Kyoto/Audio/NAxalInternal.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/RProductionFlags.hpp"
#include "rstl/single_ptr.hpp"

namespace NAxalInternal {

static const float kVolumeNotSet = -1.1754944e-38f;

static rstl::single_ptr< int > sAuxWorkingBuffer;

uint GetFrameSampleCount() { return RProductionFlags::gAudioOutputRate / 200; }

int* GetAuxWorkingBuffer() { return sAuxWorkingBuffer.get(); }

void AllocateAuxWorkingBuffer() {
  if (sAuxWorkingBuffer.get() != nullptr) {
    return;
  }
  // 24 channels
  const uint size = GetFrameSampleCount() * 24 * uint(sizeof(int));
  sAuxWorkingBuffer.reset(static_cast< int* >(
      CMemory::Alloc(size, IAllocator::EHint(IAllocator::kHI_TopOfHeap | IAllocator::kHI_Aligned),
                     IAllocator::kSC_Default, 0x40, "NA", "int32")));
}

void ClearAuxWorkingBuffer() { sAuxWorkingBuffer.reset(); }

uint GetChannelFlagForChannel(uint mask, int channel) {
  int left = channel + 1;
  for (uint i = 0; i < 6; ++i) {
    if ((mask & (1 << i)) != 0 && --left == 0) {
      return 1 << i;
    }
  }
  return 0;
}

SSysVoiceInfo::SSysVoiceInfo()
: mVoice()
, mState(kVS_Free)
, mNextBuffer(0)
, mQueuedBuffers(0)
, mLowFrequency(false)
, mUsesSplitter(false)
, mPaused(false)
, mVoiceId(-1)
, mAreaId(CObjectId::Invalid()) {
  ResetInternal();
}

void SSysVoiceInfo::ResetInternal() {
  mDropTimeout = 10;
  mLowFrequency = false;
  mUsesSplitter = false;
  mState = kVS_Free;
  mNextBuffer = 0;
  mQueuedBuffers = 0;
  mPaused = false;
  mVoiceId = -1;
  mAreaId = CObjectId::Invalid();
  mVolume = kVolumeNotSet;
  for (uint i = 0; i < mDryVolumes.size(); ++i) {
    mDryVolumes[i] = kVolumeNotSet;
  }
  for (int i = 0; i < kNumWetMixes; ++i) {
    mWetSends[i].mMix = nullptr;
    mWetSends[i].mVolume = kVolumeNotSet;
  }
}

SSysVoiceInfo::~SSysVoiceInfo() {}

void SSysVoiceInfo::UseSplitter(nn::audio::AudioRendererConfig* config, uint sampleRate) {
  if (mState != kVS_Free) {
    nn::audio::AcquireSplitter(config, &mSplitter, sampleRate, 1, 5);
    nn::audio::SetVoiceDestination(config, &mVoice, &mSplitter);
    mUsesSplitter = true;
  }
}

void SSysVoiceInfo::Reset(nn::audio::AudioRendererConfig* config) {
  if (mUsesSplitter) {
    nn::audio::ReleaseSplitter(config, &mSplitter);
    mUsesSplitter = false;
  }
  nn::audio::ReleaseVoiceSlot(config, &mVoice);
  ResetInternal();
}

void SSysVoiceInfo::SetState(EVoiceState state) { mState = state; }

bool SSysVoiceInfo::Append(const NAxal::SPlayCommand& command) {
  if (command.mData == nullptr || command.mSize == 0) {
    return false;
  }
  nn::audio::WaveBuffer& buffer = mBuffers[mNextBuffer];
  buffer.buffer = command.mData;
  buffer.size = command.mSize;
  buffer.startSampleOffset = command.mStart;
  buffer.endSampleOffset = command.mEnd;
  buffer.loop = command.mLoop;
  buffer.isEndOfStream = command.mEndOfStream;
  buffer.pContext = command.mContext;
  buffer.contextSize = command.mContextSize;
  if (!nn::audio::AppendWaveBuffer(&mVoice, &buffer)) {
    return false;
  }
  mNextBuffer = ~mNextBuffer & 1;
  ++mQueuedBuffers;
  return true;
}

const nn::audio::WaveBuffer* SSysVoiceInfo::FinishedBuffer() {
  const nn::audio::WaveBuffer* buffer = nn::audio::GetReleasedWaveBuffer(&mVoice);
  if (buffer != nullptr) {
    --mQueuedBuffers;
  }
  return buffer;
}

bool SSysVoiceInfo::BufferQueueEmpty() const { return mQueuedBuffers == 0; }

bool SSysVoiceInfo::BufferQueueFull() const { return mQueuedBuffers == 2; }

int SSysVoiceInfo::PlayingBufferCount() const {
  if (mState == kVS_Free) {
    return 0;
  }
  return nn::audio::GetWaveBufferCount(&mVoice);
}

void SSysVoiceInfo::DropAllBuffers() {
  nn::audio::FlushWaveBuffers(&mVoice);
  mQueuedBuffers = 0;
  --mDropTimeout;
}

bool SSysVoiceInfo::DropBuffersTimedOut() const { return mDropTimeout < 1; }

bool SSysVoiceInfo::IsLive() const { return mState != kVS_Free && mState < kVS_Stopping; }

void SSysVoiceInfo::SetVolume(float volume) {
  if (IsLive() && mVolume != volume) {
    nn::audio::SetVoiceVolume(&mVoice, volume);
    mVolume = volume;
  }
}

float SSysVoiceInfo::GetVolume() { return IsLive() ? mVolume : 0.f; }

bool SSysVoiceInfo::SetDryMixerVolume(nn::audio::SubMixType* mix, int channel, float direct, float obstructed) {
  if (!IsLive()) {
    return false;
  }
  bool changed = false;
  if (mUsesSplitter) {
    if (mDryVolumes[channel] != direct) {
      nn::audio::SetSplitterMixVolume(&mSplitter, 0, mix, CMath::Clamp(-128.f, direct, 128.f), 0, channel);
      mDryVolumes[channel] = direct;
      changed = true;
    }
    if (mDryVolumes[channel + 6] != obstructed) {
      nn::audio::SetSplitterMixVolume(&mSplitter, 0, mix, CMath::Clamp(-128.f, obstructed, 128.f), 0,
                                      channel + 6);
      mDryVolumes[channel + 6] = obstructed;
      changed = true;
    }
  } else {
    if (mDryVolumes[channel] != direct) {
      nn::audio::SetVoiceMixVolume(&mVoice, mix, CMath::Clamp(-128.f, direct, 128.f), 0, channel);
      mDryVolumes[channel] = direct;
      changed = true;
    }
    if (mDryVolumes[channel + 6] != obstructed) {
      nn::audio::SetVoiceMixVolume(&mVoice, mix, CMath::Clamp(-128.f, obstructed, 128.f), 0, channel + 6);
      mDryVolumes[channel + 6] = obstructed;
      changed = true;
    }
  }
  return changed;
}

bool SSysVoiceInfo::SetMixerVolume(nn::audio::SubMixType* mix, int channel, float volume) {
  if (!IsLive() || mDryVolumes[channel] == volume) {
    return false;
  }
  const float clamped = CMath::Clamp(-128.f, volume, 128.f);
  if (mUsesSplitter) {
    nn::audio::SetSplitterMixVolume(&mSplitter, 0, mix, clamped, 0, channel);
  } else {
    nn::audio::SetVoiceMixVolume(&mVoice, mix, clamped, 0, channel);
  }
  mDryVolumes[channel] = volume;
  return true;
}

void SSysVoiceInfo::SetDryDestination(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* mix) {
  if (mUsesSplitter) {
    if (mix != nullptr) {
      nn::audio::SetSplitterDestination(config, &mSplitter, 0, mix);
    } else {
      nn::audio::ClearSplitterDestination(config, &mSplitter, 0);
    }
  } else if (mix != nullptr) {
    nn::audio::SetVoiceDestination(config, &mVoice, mix);
  } else {
    nn::audio::ClearVoiceDestination(config, &mVoice);
  }
}

bool SSysVoiceInfo::SetWetDestination(nn::audio::AudioRendererConfig* config, uint wetMix,
                                      nn::audio::SubMixType* mix) {
  if (!mUsesSplitter || mWetSends[wetMix].mMix == mix) {
    return false;
  }
  if (mix != nullptr) {
    nn::audio::SetSplitterDestination(config, &mSplitter, wetMix + 1, mix);
  } else {
    nn::audio::ClearSplitterDestination(config, &mSplitter, wetMix + 1);
  }
  mWetSends[wetMix].mMix = mix;
  mWetSends[wetMix].mVolume = kVolumeNotSet;
  return true;
}

bool SSysVoiceInfo::SetWetChannelVolume(uint wetMix, nn::audio::SubMixType* mix, int channel, float volume) {
  if (!IsLive() || !mUsesSplitter || mWetSends[wetMix].mVolume == volume) {
    return false;
  }
  nn::audio::SetSplitterMixVolume(&mSplitter, wetMix + 1, mix, CMath::Clamp(-128.f, volume, 128.f), 0, channel);
  mWetSends[wetMix].mVolume = volume;
  return true;
}

void SSysVoiceInfo::SetSrcQuality(NAxal::ESRCQuality quality) {
  switch (quality) {
  case NAxal::kSQ_Low:
    nn::audio::SetVoiceSrcQuality(&mVoice, nn::audio::VoiceType::SrcQuality_Low);
    break;
  case NAxal::kSQ_Default:
    nn::audio::SetVoiceSrcQuality(&mVoice, nn::audio::VoiceType::SrcQuality_Default);
    break;
  case NAxal::kSQ_High:
    nn::audio::SetVoiceSrcQuality(&mVoice, nn::audio::VoiceType::SrcQuality_High);
    break;
  }
}

} // namespace NAxalInternal
