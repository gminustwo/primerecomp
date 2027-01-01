#pragma once

#include "Kyoto/Audio/CAxalCPUEffectInterAuralCrosstalk.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class IAxalCPUEffect;

namespace NAxal {
enum EOutputDevice : int { kOD_0, kOD_1, kOD_2, kOD_3 }; // which is which isn't known
}

// The effects that everything goes through, one chain for each kind of output device.
class CAudioOutputDeviceManager {
public:
  enum EState : int { kS_Ready, kS_FadeOut, kS_FadeIn, kS_ShutDown }; // the names are guesses, here and below

  inline CAudioOutputDeviceManager()
  : mState(kS_Ready), mFade(0.f), mDevice(NAxal::EOutputDevice(-1)), mWantedDevice(NAxal::EOutputDevice(-1)) {}

  void Startup();
  void PrepareForShutdown();
  bool CanShutDown() const;
  void Shutdown();
  void Update(float dt);
  void SetOutputDeviceImmediate(NAxal::EOutputDevice device);
  void SetOutputDeviceGradual(NAxal::EOutputDevice device);
  inline NAxal::EOutputDevice GetOutputDevice() const { return mDevice; } // the name is a guess

  void ConfigureEffectChainBegin(uint count);
  void ConfigureEffectChainEnd(NAxal::EOutputDevice device);
  void AddEffect(const NAxal::SDelayProperties& properties);
  void AddEffect(const NAxal::SFilterEffectProperties& properties);
  void AddEffect(const NAxal::SCompressorProperties& properties);
  void AddEffect(const NAxal::SSoundLevelMeterEffectProperties& properties);
  void AddEffect(const NAxal::SLimiterProperties& properties);
  void AddEffect(const NAxal::SInterAuralCrosstalkSettings& settings);

private:
  typedef rstl::vector< rstl::ncrc_ptr< IAxalCPUEffect > > TEffects;

  void ApplyDevice();

  EState mState;
  float mFade; // what is left of it
  NAxal::EOutputDevice mDevice;
  NAxal::EOutputDevice mWantedDevice;
  TEffects mEffects[4];
  TEffects mNewEffects; // the chain that is being put together
};
CHECK_SIZEOF(CAudioOutputDeviceManager, 0x60);
