#pragma once

#include "Kyoto/Audio/CAxalCPUEffectInterAuralCrosstalk.hpp"
#include "Kyoto/Audio/NAxalAcoustics.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "types.h"

struct SLdrBiquadFilterSettings;
struct SLdrChannelContributionModifiers;
struct SLdrChorusSettings;
struct SLdrCompressorSettings;
struct SLdrDelaySettings;
struct SLdrFlangerSettings;
struct SLdrInterAuralCrosstalkSettings;
struct SLdrLimiterSettings;
struct SLdrOverdriveSettings;
struct SLdrPitchshiftSettings;
struct SLdrReverbI3DL2Settings;
struct SLdrReverbSettings;
struct SLdrSoundLevelMeterSettings;

// The audio engine of this game has no effects for these four, so the names, and whose they are, are guesses.
namespace NAxal {

struct SChorusProperties {
  float x0_;
  CMayaSpline x8_;
  float x40_;
  CMayaSpline x48_;
  float x80_;
  CMayaSpline x88_;
  float xc0_;
  CMayaSpline xc8_;
  uint x100_;
  CMayaSpline x108_;
};
CHECK_SIZEOF(SChorusProperties, 0x140);

struct SFlangerProperties {
  float x0_;
  CMayaSpline x8_;
  uint x40_;
  CMayaSpline x48_;
  float x80_;
  CMayaSpline x88_;
  uint xc0_;
  CMayaSpline xc8_;
  uint x100_;
  CMayaSpline x108_;
};
CHECK_SIZEOF(SFlangerProperties, 0x140);

struct SPitchshifterProperties {
  uint x0_;
  CMayaSpline x8_;
};
CHECK_SIZEOF(SPitchshifterProperties, 0x40);

struct SOverdriveProperties {
  int mDistortionType;
  uint x4_;
  CMayaSpline x8_;
  uint x40_;
  CMayaSpline x48_;
};
CHECK_SIZEOF(SOverdriveProperties, 0x80);

} // namespace NAxal

// Makes the audio engine's settings of what a room's file says.
namespace NAudioEffectParameters {
NAxal::SReverbProperties ConvertReverb(const SLdrReverbSettings& settings);
NAxal::SReverbProperties ConvertReverb(const SLdrReverbI3DL2Settings& settings); // always the same one
NAxal::SReverbI3DL2Properties ConvertReverbI3DL2(const SLdrReverbI3DL2Settings& settings);
NAxal::SChorusProperties ConvertChorus(const SLdrChorusSettings& settings);
NAxal::SDelayProperties ConvertDelay(const SLdrDelaySettings& settings);
NAxal::SPitchshifterProperties ConvertPitchshifter(const SLdrPitchshiftSettings& settings);
NAxal::SOverdriveProperties ConvertOverdrive(const SLdrOverdriveSettings& settings);
NAxal::SCompressorProperties ConvertCompressor(const SLdrCompressorSettings& settings);
NAxal::SFlangerProperties ConvertFlanger(const SLdrFlangerSettings& settings);
NAxal::SFilterEffectProperties ConvertFilter(const SLdrBiquadFilterSettings& settings);
NAxal::SSoundLevelMeterEffectProperties ConvertMeter(const SLdrSoundLevelMeterSettings& settings);
NAxal::SLimiterProperties ConvertLimiter(const SLdrLimiterSettings& settings);
NAxal::SInterAuralCrosstalkSettings ConvertInterAuralCrosstalk(const SLdrInterAuralCrosstalkSettings& settings);
NAxal::SChannelContribution ConvertChannelContribution(const SLdrChannelContributionModifiers& settings);
} // namespace NAudioEffectParameters
