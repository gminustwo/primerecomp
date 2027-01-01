#include "MetroidPrime/NAudioEffectParameters.hpp"

#include "Kyoto/Audio/NAxal.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBiquadFilterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChannelContributionModifiers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChorusSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCompressorSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDelaySettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlangerSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterAuralCrosstalkSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLimiterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOverdriveSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPitchshiftSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbI3DL2Settings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterSettings.hpp"

// Some of the loaded numbers are really floats.
static inline float AsFloat(uint bits) { return __builtin_bit_cast(float, bits); }

namespace NAudioEffectParameters {

NAxal::SReverbProperties ConvertReverb(const SLdrReverbSettings& settings) {
  return NAxal::SReverbProperties{NAxal::EReverbEarlyMode(settings.mReverbEarlyMode),
                                  NAxal::EReverbLateMode(settings.mReverbLateMode),
                                  settings.x158_,
                                  settings.x0_,
                                  settings.x15c_,
                                  settings.x38_,
                                  settings.x160_,
                                  settings.x70_,
                                  settings.x164_,
                                  settings.xa8_,
                                  settings.x168_,
                                  settings.xe0_,
                                  settings.x16c_,
                                  settings.x118_};
}

NAxal::SReverbI3DL2Properties ConvertReverbI3DL2(const SLdrReverbI3DL2Settings& settings) {
  // The file has dB and percent where the reverb takes hundredths.
  return NAxal::SReverbI3DL2Properties{
      settings.x268_ * 100.f, settings.x0_,   settings.x26c_ * 100.f, settings.x38_,  settings.x270_, settings.x70_,
      settings.x274_,         settings.xa8_,  settings.x278_ * 100.f, settings.xe0_,  settings.x27c_, settings.x118_,
      settings.x280_ * 100.f, settings.x150_, settings.x284_,         settings.x188_, settings.x288_, settings.x1c0_,
      settings.x28c_,         settings.x1f8_, settings.x290_,         settings.x230_};
}

NAxal::SChorusProperties ConvertChorus(const SLdrChorusSettings& settings) {
  return NAxal::SChorusProperties{settings.x118_, settings.x0_,   settings.x11c_, settings.x38_,  settings.x120_,
                                  settings.x70_,  settings.x124_, settings.xa8_,  settings.x128_, settings.xe0_};
}

NAxal::SDelayProperties ConvertDelay(const SLdrDelaySettings& settings) {
  return NAxal::SDelayProperties{settings.xe0_, settings.xe4_, settings.xe8_, settings.xec_, settings.xf0_,
                                 settings.xf4_, settings.x0_,  settings.x38_, settings.x70_, settings.xa8_};
}

NAxal::SPitchshifterProperties ConvertPitchshifter(const SLdrPitchshiftSettings& settings) {
  return NAxal::SPitchshifterProperties{settings.x38_, settings.mSpline};
}

NAxal::SOverdriveProperties ConvertOverdrive(const SLdrOverdriveSettings& settings) {
  return NAxal::SOverdriveProperties{int(settings.mDistortionType), settings.x74_, settings.x0_, settings.x78_,
                                     settings.x38_};
}

NAxal::SCompressorProperties ConvertCompressor(const SLdrCompressorSettings& settings) {
  return NAxal::SCompressorProperties(settings.xf8_, settings.xe0_, settings.x0_, settings.xe4_, settings.x38_,
                                      settings.xe8_, settings.x70_, settings.xec_, settings.xa8_,
                                      NAxal::ConvertDbToScale(settings.xf0_), settings.xf4_);
}

NAxal::SFlangerProperties ConvertFlanger(const SLdrFlangerSettings& settings) {
  return NAxal::SFlangerProperties{settings.x118_, settings.x0_,   settings.x11c_, settings.x38_,  settings.x120_,
                                   settings.x70_,  settings.x124_, settings.xa8_,  settings.x128_, settings.xe0_};
}

NAxal::SFilterEffectProperties ConvertFilter(const SLdrBiquadFilterSettings& settings) {
  return NAxal::SFilterEffectProperties{NAxal::ConvertFilterString(settings.x0_), AsFloat(settings.x18_)};
}

NAxal::SSoundLevelMeterEffectProperties ConvertMeter(const SLdrSoundLevelMeterSettings& settings) {
  return NAxal::SSoundLevelMeterEffectProperties{int(settings.mMeterMode)};
}

NAxal::SLimiterProperties ConvertLimiter(const SLdrLimiterSettings& settings) {
  return NAxal::SLimiterProperties{settings.x0_, settings.x4_, settings.x8_};
}

NAxal::SInterAuralCrosstalkSettings ConvertInterAuralCrosstalk(const SLdrInterAuralCrosstalkSettings& settings) {
  return NAxal::SInterAuralCrosstalkSettings{settings.x0_, settings.x4_};
}

NAxal::SChannelContribution ConvertChannelContribution(const SLdrChannelContributionModifiers& settings) {
  return NAxal::SChannelContribution(settings.x0_, settings.x4_, settings.x8_, AsFloat(settings.xc_));
}

NAxal::SReverbProperties ConvertReverb(const SLdrReverbI3DL2Settings&) {
  const CMayaSpline none;
  return NAxal::SReverbProperties{NAxal::kREM_LargeRoom, NAxal::kRLM_Hall, 0.1f, none, 1.f, none, 0.5f, none, 1.f,
                                  none,                  0.5f,             none, 0.5f, none};
}

} // namespace NAudioEffectParameters
