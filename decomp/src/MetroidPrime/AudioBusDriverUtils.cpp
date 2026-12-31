#include "MetroidPrime/AudioBusDriverUtils.hpp"

#include "Kyoto/Audio/CAudioBusInstance.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/Math/CMath.hpp"

namespace {
// Which spline counts, and what it changes. The names are guesses.
enum EAudioBusParameter {
  kABP_Volume,
  kABP_LowPass,
  kABP_Filter,
  kABP_Send,
  kABP_Pitch,
  kABP_DryLevel,
  kABP_OtherFilter,
};
}

void AddAudioBusDriverSettingsBuses(const SLdrAudioBusDriverSettings& settings, CAudioManager::TBusses& busses,
                                    CAudioManager::TBusses& ownBusses) {
  for (const uchar id : settings.x10_) {
    if (id == 0) {
      continue;
    }
    busses.set(id);
    ownBusses.set(id);
    if (int(settings.mAudioBusSettingsApplyMode) == 0) {
      if (const CAudioBusInstance* const bus = CAudioManager::GetAudioBusById(id)) {
        busses |= bus->GetBusses();
      }
    }
  }
  if (settings.x209_) {
    busses = ~busses;
  }
}

const CMayaSpline& GetAudioBusDriverSettingsSpline(const SLdrAudioBusDriverSettings& settings) {
  switch (int(settings.mAudioBusParameterType)) {
  case kABP_LowPass:
    return settings.x70_;
  case kABP_Filter:
    return settings.xc0_;
  case kABP_Send:
    return settings.xf8_;
  case kABP_Pitch:
    return settings.x130_;
  case kABP_DryLevel:
    return settings.x168_;
  case kABP_OtherFilter:
    return settings.x1b8_;
  case kABP_Volume:
  default:
    return settings.x38_;
  }
}

void SendAudioBusDriverSettings(const SLdrAudioBusDriverSettings& settings, uint id,
                                const CAudioManager::TBusses& busses, float value) {
  const uint priority = uint(settings.x1fc_);
  const int parameter = int(settings.mAudioBusParameterType);
  if (settings.x208_) { // only takes away what was sent
    switch (parameter) {
    case kABP_Volume:
      if (settings.x20a_) {
        CAudioManager::ClearAudioBusOverrideClampedVolume(id, priority, busses);
      } else {
        CAudioManager::ClearAudioBusOverrideVolume(id, priority, busses);
      }
      break;
    case kABP_LowPass:
    case kABP_Filter:
    case kABP_OtherFilter:
      CAudioManager::ClearAudioBusOverrideVoiceFilter(id, priority, busses);
      break;
    case kABP_Send:
      CAudioManager::ClearAudioBusOverrideSend(id, priority, busses);
      break;
    case kABP_Pitch:
      CAudioManager::ClearAudioBusOverridePitch(id, priority, busses);
      break;
    case kABP_DryLevel:
      CAudioManager::ClearAudioBusOverrideDryLevel(id, priority, busses);
      break;
    }
    return;
  }
  const float at = GetAudioBusDriverSettingsSpline(settings).EvaluateAt(value, nullptr);
  switch (parameter) {
  case kABP_Volume:
    if (settings.x20a_) {
      CAudioManager::UpdateAudioBusOverrideClampedVolume_dB(id, priority, busses, at);
    } else {
      CAudioManager::UpdateAudioBusOverrideVolume_dB(id, priority, busses, at);
    }
    break;
  case kABP_LowPass:
    CAudioManager::UpdateAudioBusOverrideVoiceFilter(id, priority, busses, LowPassAt(int(at)));
    break;
  case kABP_Filter:
    CAudioManager::UpdateAudioBusOverrideVoiceFilter(
        id, priority, busses, NAxal::ConvertFilterString(settings.xa8_).ComputeFade(at, NAxal::GetSampleRate()));
    break;
  case kABP_Send:
    CAudioManager::UpdateAudioBusOverrideSend_dB(id, priority, busses, at);
    break;
  case kABP_Pitch:
    CAudioManager::UpdateAudioBusOverridePitch(id, priority, busses, at);
    break;
  case kABP_DryLevel:
    CAudioManager::UpdateAudioBusOverrideDryLevel_dB(id, priority, busses, at);
    break;
  case kABP_OtherFilter:
    CAudioManager::UpdateAudioBusOverrideVoiceFilter(
        id, priority, busses, NAxal::ConvertFilterString(settings.x1a0_).ComputeFade(at, NAxal::GetSampleRate()));
    break;
  }
}
