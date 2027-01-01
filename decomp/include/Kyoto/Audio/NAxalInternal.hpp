#pragma once

#include "Kyoto/CObjectId.hpp"
#include "nn/audio.hpp"
#include "rstl/array.hpp"
#include "types.h"

namespace NAxal {

// How well a voice's sample rate is converted. The names are guesses.
enum ESRCQuality : int {
  kSQ_Low,
  kSQ_Default,
  kSQ_High,
};

// One stretch of sample data for a system voice.
struct SPlayCommand {
  inline SPlayCommand()
  : mData(nullptr), mSize(0), mStart(0), mEnd(0), mLoop(false), mEndOfStream(false), mContext(nullptr)
  , mContextSize(0)
  , mChannel(0) {}

  const void* mData;
  uint mSize;
  int mStart; // in samples
  int mEnd;
  bool mLoop;
  bool mEndOfStream;
  const void* mContext; // where the decoder stands at mStart
  ulong mContextSize;
  int mChannel; // not read anywhere
};
CHECK_SIZEOF(SPlayCommand, 0x30);

} // namespace NAxal

// What Axal keeps for the voices of the console's renderer.
namespace NAxalInternal {

const int kNumWetMixes = 32;

// The names are guesses.
enum EVoiceState : int {
  kVS_Free,
  kVS_Starting,
  kVS_StartingPaused,
  kVS_Started,
  kVS_Playing,
  kVS_Paused,
  kVS_Stopping,
  kVS_Dropped, // waits until the renderer gives the buffers back
  kVS_Reserved,
};

struct alignas(0x40) SSysVoiceInfo {
  struct SWetSend {
    inline SWetSend() : mMix(nullptr), mVolume(-1.1754944e-38f) {}

    nn::audio::SubMixType* mMix;
    float mVolume;
  };

  SSysVoiceInfo();
  ~SSysVoiceInfo();

  void ResetInternal();
  void UseSplitter(nn::audio::AudioRendererConfig* config, uint sampleRate);
  void Reset(nn::audio::AudioRendererConfig* config);
  void SetState(EVoiceState state);
  bool Append(const NAxal::SPlayCommand& command);
  const nn::audio::WaveBuffer* FinishedBuffer();
  bool BufferQueueEmpty() const;
  bool BufferQueueFull() const;
  int PlayingBufferCount() const;
  void DropAllBuffers();
  bool DropBuffersTimedOut() const;
  bool IsLive() const;
  void SetVolume(float volume);
  float GetVolume();
  // Those that return bool say whether something changed.
  bool SetDryMixerVolume(nn::audio::SubMixType* mix, int channel, float direct, float obstructed);
  bool SetMixerVolume(nn::audio::SubMixType* mix, int channel, float volume);
  void SetDryDestination(nn::audio::AudioRendererConfig* config, nn::audio::SubMixType* mix);
  bool SetWetDestination(nn::audio::AudioRendererConfig* config, uint wetMix, nn::audio::SubMixType* mix);
  bool SetWetChannelVolume(uint wetMix, nn::audio::SubMixType* mix, int channel, float volume);
  void SetSrcQuality(NAxal::ESRCQuality quality);

  nn::audio::VoiceType mVoice;
  EVoiceState mState;
  ushort mNextBuffer;
  short mQueuedBuffers;
  short mDropTimeout; // updates until a dropped voice is given up
  bool mLowFrequency;
  bool mUsesSplitter;
  bool mPaused;
  int mVoiceId; // the CAxalVoice it plays for
  CObjectId mAreaId;
  // A volume nobody asks for means that it wasn't set yet.
  float mVolume;
  nn::audio::WaveBuffer mBuffers[2];
  nn::audio::SplitterType mSplitter; // its first way is the dry mix, the others are the wet mixes
  rstl::array< float, 12 > mDryVolumes; // direct, then through the obstruction filter
  rstl::array< SWetSend, kNumWetMixes > mWetSends;
};
CHECK_SIZEOF(SSysVoiceInfo, 0x300);
CHECK_OFFSETOF(SSysVoiceInfo, mBuffers, 0x30);
CHECK_OFFSETOF(SSysVoiceInfo, mWetSends, 0xe8);

// In 5 ms, which is what the renderer mixes at once.
uint GetFrameSampleCount();
int* GetAuxWorkingBuffer();
void AllocateAuxWorkingBuffer();
void ClearAuxWorkingBuffer();
// The bit of the channel'th channel that is set in the mask, or 0.
uint GetChannelFlagForChannel(uint mask, int channel);

} // namespace NAxalInternal
