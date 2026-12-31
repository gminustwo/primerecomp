#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBiquadFilterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCompressorSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDelaySettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrInterAuralCrosstalkSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLimiterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbI3DL2Settings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterSettings.hpp"

struct SLdrAudioPluginEffectSettings final {
  SLdrReverbSettings mReverbSettings;
  SLdrReverbI3DL2Settings mReverbI3DL2Settings;
  SLdrDelaySettings mDelaySettings;
  SLdrBiquadFilterSettings mBiquadFilterSettings;
  SLdrCompressorSettings mCompressorSettings;
  SLdrSoundLevelMeterSettings mSoundLevelMeterSettings;
  SLdrLimiterSettings mLimiterSettings;
  SLdrInterAuralCrosstalkSettings mInterAuralCrosstalkSettings;
  ELdrAcousticEffectType mAcousticEffectType;
  bool x63c_;

  SLdrAudioPluginEffectSettings();
  SLdrAudioPluginEffectSettings(SLdrAudioPluginEffectSettings&& other) = default;
  ~SLdrAudioPluginEffectSettings();
  SLdrAudioPluginEffectSettings& operator=(SLdrAudioPluginEffectSettings&& other) = default;

  static void Load(SLdrAudioPluginEffectSettings& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAudioPluginEffectSettings& from, SLdrAudioPluginEffectSettings& to);
  static SLdrAudioPluginEffectSettings MakeCopy(const SLdrAudioPluginEffectSettings& from);
};
CHECK_SIZEOF(SLdrAudioPluginEffectSettings, 0x640);
