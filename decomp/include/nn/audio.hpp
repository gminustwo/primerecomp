#pragma once

#include "nn/os.hpp"
#include "types.h"

// The console's audio library: its renderer mixes voices into sub mixes, sub mixes into the final mix and that one into
// a device, with effects on the way. The names of the fields are the library's as far as they are known.
namespace nn {
namespace diag {
namespace detail {
[[noreturn]] void AbortImpl(const char* condition, const char* function, const char* file, int line,
                            const Result* result, const char* format, ...);
} // namespace detail
} // namespace diag

namespace os {

// Signaled by another process.
struct SystemEventType { ulong x0_[5]; bool mState; };
class SystemEvent {
public:
  inline SystemEvent() { mEvent.mState = false; }
  inline SystemEvent(EventClearMode mode, bool interProcess);
  inline ~SystemEvent();

  inline SystemEventType* GetBase() { return &mEvent; }

private:
  SystemEventType mEvent;
};
CHECK_SIZEOF(SystemEvent, 0x30);

Result CreateSystemEvent(SystemEventType* event, EventClearMode mode, bool interProcess);
void DestroySystemEvent(SystemEventType* event);
void WaitSystemEvent(SystemEventType* event);
bool TryWaitSystemEvent(SystemEventType* event);
bool TimedWaitSystemEvent(SystemEventType* event, TimeSpan time);
void SignalSystemEvent(SystemEventType* event);
void ClearSystemEvent(SystemEventType* event);

inline SystemEvent::SystemEvent(EventClearMode mode, bool interProcess) {
  const Result result = CreateSystemEvent(&mEvent, mode, interProcess);
  if (!result.IsSuccess()) {
    diag::detail::AbortImpl("", "", "", 0, &result, "");
  }
}

inline SystemEvent::~SystemEvent() {
  if (mEvent.mState) {
    DestroySystemEvent(&mEvent);
  }
}

} // namespace os

namespace audio {

enum ChannelMapping {
  ChannelMapping_FrontLeft,
  ChannelMapping_FrontRight,
  ChannelMapping_FrontCenter,
  ChannelMapping_LowFrequency,
  ChannelMapping_RearLeft,
  ChannelMapping_RearRight,
};

enum SampleFormat : int {
  SampleFormat_Invalid,
  SampleFormat_PcmInt8,
  SampleFormat_PcmInt16,
  SampleFormat_PcmInt24,
  SampleFormat_PcmInt32,
  SampleFormat_PcmFloat,
  SampleFormat_Adpcm,
};

// The names of the fields are the library's as far as they are known.
struct AdpcmHeaderInfo {
  short coefficients[16];
  uchar x20_[0x20];
  alignas(0x40) ushort predictor; // these three are where the decoder starts
  short history[2];
  int sampleCount;
  int sampleRate;
  bool loop;
  int loopStart;
  int loopEnd; // the last one
};
CHECK_SIZEOF(AdpcmHeaderInfo, 0x80);
void ParseAdpcmHeader(AdpcmHeaderInfo* out, const void* header, size_t size);

struct AudioRendererParameter {
  int sampleRate;
  int sampleCount;
  int mixBufferCount;
  int subMixCount;
  int voiceCount;
  int sinkCount;
  int effectCount;
  int performanceFrameCount;
  bool isVoiceDropEnabled;
  int splitterCount;
  int splitterSendChannelCount;
  int x2c_[4];
};
CHECK_SIZEOF(AudioRendererParameter, 0x3c);

struct AudioRendererConfig { ulong x0_[15]; };
struct AudioRendererHandle { ulong x0_; ulong x8_; };
struct AudioDeviceName { char name[256]; };

// Handles of the renderer's parts: nobody looks into them.
struct VoiceType {
  enum PlayState { PlayState_Play, PlayState_Stop, PlayState_Pause };
  enum SrcQuality { SrcQuality_Default, SrcQuality_High, SrcQuality_Low };

  static const int PitchMax = 2;

  void* _pVoiceInfo;
};
struct SplitterType { void* _pSplitterInfo; };
struct SubMixType { void* _pMixInfo; };
struct FinalMixType { void* _pMixInfo; };
struct DeviceSinkType { void* _pSinkInfo; };
struct CircularBufferSinkType { void* _pSinkInfo; };
struct MemoryPoolType { void* _pMemPoolInfo; };
// The names are guesses.
enum MemoryPoolState {
  MemoryPoolState_RequestAttach,
  MemoryPoolState_Attached,
  MemoryPoolState_RequestDetach,
  MemoryPoolState_Detached,
};
struct AuxType { void* _pEffectInfo; };
struct DelayType { void* _pEffectInfo; };
struct ReverbType { void* _pEffectInfo; };
struct I3dl2ReverbType { void* _pEffectInfo; };
struct BiquadFilterType { void* _pEffectInfo; };

// The effects computed by the program itself.
struct AuxDelayType { ulong x0_[2]; };
struct AuxReverbType { ulong x0_[2]; };
struct AuxI3dl2ReverbType { ulong x0_[2]; };
struct AuxLimiterType { ulong x0_[2]; };

struct WaveBuffer {
  const void* buffer;
  size_t size;
  int startSampleOffset;
  int endSampleOffset;
  bool loop;
  bool isEndOfStream;
  const void* pContext;
  size_t contextSize;
  int loopStartSampleOffset;
  int loopEndSampleOffset;
  ulong x38_;
};
CHECK_SIZEOF(WaveBuffer, 0x40);

struct BiquadFilterParameter {
  bool enable;
  short numerator[3];
  short denominator[2];
};
CHECK_SIZEOF(BiquadFilterParameter, 0xc);

struct DelayParameterSet {
  TimeSpan delayTime;
  float inGain;
  float feedbackGain;
  float outGain;
  float channelSpread;
  float lowPassAmount;
};
CHECK_SIZEOF(DelayParameterSet, 0x20);

struct ReverbParameterSet {
  int earlyMode;
  float earlyGain;
  float preDelayTime;
  int lateMode;
  float lateGain;
  float decayTime;
  float hfDecayRatio;
  float coloration;
  float reverbGain;
  float outGain;
  float dryGain;
};
CHECK_SIZEOF(ReverbParameterSet, 0x2c);

struct I3dl2ReverbParameterSet {
  float roomGain;
  float roomHfGain;
  float lateReverbDecayTime;
  float lateReverbHfDecayRatio;
  float reflectionsGain;
  float reflectionDelayTime;
  float reverbGain;
  float lateReverbDelayTime;
  float reverbDiffusion;
  float reverbDensity;
  float hfReference;
  float dryGain;
};
CHECK_SIZEOF(I3dl2ReverbParameterSet, 0x30);

// Times up to 300 ms. The threshold is a sample value.
struct LimiterParameterSet {
  TimeSpan attackTime;
  TimeSpan releaseTime;
  int threshold;
};
CHECK_SIZEOF(LimiterParameterSet, 0x18);

void InitializeAudioRendererParameter(AudioRendererParameter* parameter);
size_t GetAudioRendererWorkBufferSize(const AudioRendererParameter& parameter);
size_t GetAudioRendererConfigWorkBufferSize(const AudioRendererParameter& parameter);
Result OpenAudioRenderer(AudioRendererHandle* handle, os::SystemEvent* event,
                         const AudioRendererParameter& parameter, void* workBuffer, size_t workBufferSize);
void CloseAudioRenderer(AudioRendererHandle handle);
Result StartAudioRenderer(AudioRendererHandle handle);
void StopAudioRenderer(AudioRendererHandle handle);
void InitializeAudioRendererConfig(AudioRendererConfig* config, const AudioRendererParameter& parameter,
                                   void* workBuffer, size_t workBufferSize);
Result RequestUpdateAudioRenderer(AudioRendererHandle handle, const AudioRendererConfig* config);

bool AcquireVoiceSlot(AudioRendererConfig* config, VoiceType* voice, int sampleRate, int channelCount,
                      SampleFormat format, int priority, const void* adpcmParameter, size_t adpcmParameterSize);
void ReleaseVoiceSlot(AudioRendererConfig* config, VoiceType* voice);
bool IsVoiceValid(const VoiceType* voice);
bool IsVoiceDroppedFlagOn(const VoiceType* voice);
void ResetVoiceDroppedFlag(VoiceType* voice);
void SetVoicePriority(VoiceType* voice, int priority);
int GetVoicePriority(const VoiceType* voice);
void SetVoicePlayState(VoiceType* voice, VoiceType::PlayState state);
VoiceType::PlayState GetVoicePlayState(const VoiceType* voice);
void SetVoicePitch(VoiceType* voice, float pitch);
void SetVoiceVolume(VoiceType* voice, float volume);
void SetVoiceSrcQuality(VoiceType* voice, VoiceType::SrcQuality quality);
void SetVoiceBiquadFilterParameter(VoiceType* voice, int index, const BiquadFilterParameter& parameter);
int GetVoiceSampleRate(const VoiceType* voice);
int GetVoiceChannelCount(const VoiceType* voice);
long GetVoicePlayedSampleCount(const VoiceType* voice);
bool AppendWaveBuffer(VoiceType* voice, const WaveBuffer* buffer);
const WaveBuffer* GetReleasedWaveBuffer(VoiceType* voice);
int GetWaveBufferCount(const VoiceType* voice);
void FlushWaveBuffers(VoiceType* voice);
void SetVoiceDestination(AudioRendererConfig* config, VoiceType* voice, SubMixType* mix);
void SetVoiceDestination(AudioRendererConfig* config, VoiceType* voice, FinalMixType* mix);
void SetVoiceDestination(AudioRendererConfig* config, VoiceType* voice, SplitterType* splitter);
void ClearVoiceDestination(AudioRendererConfig* config, VoiceType* voice);
void SetVoiceMixVolume(VoiceType* voice, SubMixType* mix, float volume, int source, int destination);
void SetVoiceMixVolume(VoiceType* voice, FinalMixType* mix, float volume, int source, int destination);

bool AcquireSplitter(AudioRendererConfig* config, SplitterType* splitter, int sampleRate, int sourceChannels,
                     int destinations);
void ReleaseSplitter(AudioRendererConfig* config, SplitterType* splitter);
void SetSplitterDestination(AudioRendererConfig* config, SplitterType* splitter, int index, SubMixType* mix);
void ClearSplitterDestination(AudioRendererConfig* config, SplitterType* splitter, int index);
void SetSplitterMixVolume(SplitterType* splitter, int index, SubMixType* mix, float volume, int source,
                          int destination);

bool AcquireSubMix(AudioRendererConfig* config, SubMixType* mix, int sampleRate, int bufferCount);
void ReleaseSubMix(AudioRendererConfig* config, SubMixType* mix);
void SetSubMixDestination(AudioRendererConfig* config, SubMixType* mix, SubMixType* destination);
void SetSubMixDestination(AudioRendererConfig* config, SubMixType* mix, FinalMixType* destination);
void SetSubMixVolume(SubMixType* mix, float volume);
void SetSubMixMixVolume(SubMixType* mix, SubMixType* destination, float volume, int source, int to);
void SetSubMixMixVolume(SubMixType* mix, FinalMixType* destination, float volume, int source, int to);
bool AcquireFinalMix(AudioRendererConfig* config, FinalMixType* mix, int bufferCount);
void ReleaseFinalMix(AudioRendererConfig* config, FinalMixType* mix);
void SetFinalMixVolume(FinalMixType* mix, float volume);

Result AddDeviceSink(AudioRendererConfig* config, DeviceSinkType* sink, FinalMixType* mix, const signed char* input,
                     int inputCount, const char* device);
void RemoveDeviceSink(AudioRendererConfig* config, DeviceSinkType* sink, FinalMixType* mix);
size_t GetSampleByteSize(SampleFormat format);
size_t GetRequiredBufferSizeForCircularBufferSink(const AudioRendererParameter* parameter, int inputCount,
                                                  int frames, SampleFormat format);
Result AddCircularBufferSink(AudioRendererConfig* config, CircularBufferSinkType* sink, FinalMixType* mix,
                             const signed char* input, int inputCount, void* buffer, size_t bufferSize,
                             SampleFormat format);
void RemoveCircularBufferSink(AudioRendererConfig* config, CircularBufferSinkType* sink, FinalMixType* mix);
size_t ReadCircularBufferSink(CircularBufferSinkType* sink, void* out, size_t size);
void AcquireAudioDeviceNotificationForOutput(os::SystemEvent* event);
void GetActiveAudioDeviceName(AudioDeviceName* name);
int GetActiveAudioDeviceChannelCountForOutput();

// Effects work in the order they are added. One that is not enabled any more is still in use until it is removable.
Result AddBiquadFilter(AudioRendererConfig* config, BiquadFilterType* filter, SubMixType* mix);
void RemoveBiquadFilter(AudioRendererConfig* config, BiquadFilterType* filter, SubMixType* mix);
void SetBiquadFilterEnabled(BiquadFilterType* filter, bool enabled);
bool IsBiquadFilterRemovable(const BiquadFilterType* filter);
void SetBiquadFilterParameter(BiquadFilterType* filter, const BiquadFilterParameter& parameter);
void SetBiquadFilterInputOutput(BiquadFilterType* filter, const signed char* input, const signed char* output,
                                int count);
size_t GetRequiredBufferSizeForDelay(TimeSpan delayTimeMax, int sampleRate, int channelCount);
Result AddDelay(AudioRendererConfig* config, DelayType* delay, void* buffer, size_t bufferSize, SubMixType* mix,
                TimeSpan delayTimeMax, int channelCount);
void RemoveDelay(AudioRendererConfig* config, DelayType* delay, SubMixType* mix);
void SetDelayEnabled(DelayType* delay, bool enabled);
bool IsDelayRemovable(const DelayType* delay);
void SetDelayParameters(DelayType* delay, const DelayParameterSet* parameters);
void SetDelayInputOutput(DelayType* delay, const signed char* input, const signed char* output, int count);
size_t GetRequiredBufferSizeForReverb(int sampleRate, int channelCount);
Result AddReverb(AudioRendererConfig* config, ReverbType* reverb, void* buffer, size_t bufferSize, SubMixType* mix,
                 int channelCount);
void RemoveReverb(AudioRendererConfig* config, ReverbType* reverb, SubMixType* mix);
void SetReverbEnabled(ReverbType* reverb, bool enabled);
bool IsReverbRemovable(const ReverbType* reverb);
void SetReverbParameters(ReverbType* reverb, const ReverbParameterSet* parameters);
void SetReverbInputOutput(ReverbType* reverb, const signed char* input, const signed char* output, int count);
size_t GetRequiredBufferSizeForI3dl2Reverb(int sampleRate, int channelCount);
Result AddI3dl2Reverb(AudioRendererConfig* config, I3dl2ReverbType* reverb, void* buffer, size_t bufferSize,
                      SubMixType* mix, int channelCount);
void RemoveI3dl2Reverb(AudioRendererConfig* config, I3dl2ReverbType* reverb, SubMixType* mix);
void SetI3dl2ReverbEnabled(I3dl2ReverbType* reverb, bool enabled);
bool IsI3dl2ReverbRemovable(const I3dl2ReverbType* reverb);
void SetI3dl2ReverbParameters(I3dl2ReverbType* reverb, const I3dl2ReverbParameterSet* parameters);
void SetI3dl2ReverbInputOutput(I3dl2ReverbType* reverb, const signed char* input, const signed char* output,
                               int count);

// An aux hands what is mixed to the program, which gives it back when it has worked on it.
size_t GetRequiredBufferSizeForAuxSendReturnBuffer(const AudioRendererParameter* parameter, int frameCount,
                                                   int channelCount);
Result AddAux(AudioRendererConfig* config, AuxType* aux, SubMixType* mix, void* sendBuffer, void* returnBuffer,
              size_t bufferSize);
Result AddAux(AudioRendererConfig* config, AuxType* aux, FinalMixType* mix, void* sendBuffer, void* returnBuffer,
              size_t bufferSize);
void RemoveAux(AudioRendererConfig* config, AuxType* aux, SubMixType* mix);
void RemoveAux(AudioRendererConfig* config, AuxType* aux, FinalMixType* mix);
void SetAuxEnabled(AuxType* aux, bool enabled);
bool IsAuxRemovable(const AuxType* aux);
void SetAuxInputOutput(AuxType* aux, const signed char* input, const signed char* output, int count);
int ReadAuxSendBuffer(AuxType* aux, int* out, int count);
int WriteAuxReturnBuffer(AuxType* aux, const int* in, int count);

// The same effects for what comes out of an aux.
size_t GetRequiredBufferSizeForAuxDelay(TimeSpan delayTimeMax, int sampleRate, int channelCount);
void InitializeAuxDelay(AuxDelayType* delay, void* buffer, size_t bufferSize, TimeSpan delayTimeMax, int sampleRate,
                        int channelCount);
void SetAuxDelayParameters(AuxDelayType* delay, const DelayParameterSet* parameters);
void SetAuxDelayInputOutput(AuxDelayType* delay, const signed char* input, const signed char* output, int count);
void ProcessAuxDelay(AuxDelayType* delay, int* out, const int* in, uint sampleCount);
size_t GetRequiredBufferSizeForAuxReverb(int sampleRate, int channelCount);
void InitializeAuxReverb(AuxReverbType* reverb, void* buffer, size_t bufferSize, int sampleRate, int channelCount);
void SetAuxReverbParameters(AuxReverbType* reverb, const ReverbParameterSet* parameters);
void SetAuxReverbInputOutput(AuxReverbType* reverb, const signed char* input, const signed char* output, int count);
void ProcessAuxReverb(AuxReverbType* reverb, int* out, const int* in, uint sampleCount);
size_t GetRequiredBufferSizeForAuxI3dl2Reverb(int sampleRate, int channelCount);
void InitializeAuxI3dl2Reverb(AuxI3dl2ReverbType* reverb, void* buffer, size_t bufferSize, int sampleRate,
                              int channelCount);
void SetAuxI3dl2ReverbParameters(AuxI3dl2ReverbType* reverb, const I3dl2ReverbParameterSet* parameters);
void SetAuxI3dl2ReverbInputOutput(AuxI3dl2ReverbType* reverb, const signed char* input, const signed char* output,
                                  int count);
void ProcessAuxI3dl2Reverb(AuxI3dl2ReverbType* reverb, int* out, const int* in, uint sampleCount);
size_t GetRequiredBufferSizeForAuxLimiter(TimeSpan lookAheadTimeMax, int sampleRate, int channelCount);
void InitializeAuxLimiter(AuxLimiterType* limiter, void* buffer, size_t bufferSize, TimeSpan attackTime,
                          TimeSpan lookAheadTimeMax, int sampleRate, int channelCount);
void SetAuxLimiterParameters(AuxLimiterType* limiter, const LimiterParameterSet* parameters);
void SetAuxLimiterInputOutput(AuxLimiterType* limiter, const signed char* input, const signed char* output,
                              int count);
void ProcessAuxLimiter(AuxLimiterType* limiter, int* out, const int* in, uint sampleCount);

bool AcquireMemoryPool(AudioRendererConfig* config, MemoryPoolType* pool, void* address, size_t size);
void ReleaseMemoryPool(AudioRendererConfig* config, MemoryPoolType* pool);
bool RequestAttachMemoryPool(MemoryPoolType* pool);
bool RequestDetachMemoryPool(MemoryPoolType* pool);
bool IsMemoryPoolAttached(const MemoryPoolType* pool);
MemoryPoolState GetMemoryPoolState(const MemoryPoolType* pool);
void* GetMemoryPoolAddress(const MemoryPoolType* pool);
size_t GetMemoryPoolSize(const MemoryPoolType* pool);
void CopyMemoryPoolData(const MemoryPoolType* pool, void* to, const void* from, size_t size);

} // namespace audio
} // namespace nn
