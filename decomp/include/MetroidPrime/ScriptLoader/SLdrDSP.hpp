#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAcousticBounds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBiquadFilterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChannelContributionModifiers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrChorusSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCompressorSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDelaySettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFlangerSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLimiterSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrOverdriveSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPitchshiftSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbI3DL2Settings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReverbSettings.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSoundLevelMeterSettings.hpp"

struct SLdrDSP final : SGOComponentProperties {
  SLdrAcousticBounds mAcousticBounds;
  SLdrChannelContributionModifiers mChannelContributionModifiers;
  SLdrReverbSettings mReverbSettings;
  SLdrChorusSettings mChorusSettings;
  SLdrDelaySettings mDelaySettings;
  SLdrReverbI3DL2Settings mReverbI3DL2Settings;
  SLdrOverdriveSettings mOverdriveSettings;
  SLdrPitchshiftSettings mPitchshiftSettings;
  SLdrCompressorSettings mCompressorSettings;
  SLdrFlangerSettings mFlangerSettings;
  SLdrBiquadFilterSettings mBiquadFilterSettings;
  SLdrSoundLevelMeterSettings mSoundLevelMeterSettings;
  SLdrLimiterSettings mLimiterSettings;
  ELdrAudioAuxBus mAudioAuxBus;
  uint x97c_;
  ELdrEffectProcessor mEffectProcessor;
  ELdrAudioEffectSplineType mAudioEffectSplineType;
  ELdrAcousticEffectType mAcousticEffectType;
  bool x98c_;
  bool x98d_;
  bool x98e_;

  SLdrDSP();
  SLdrDSP(SLdrDSP&& other) = default;
  ~SLdrDSP() override;
  SLdrDSP& operator=(SLdrDSP&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrDSP& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDSP& from, SLdrDSP& to);
  static SLdrDSP MakeCopy(const SLdrDSP& from);
};
CHECK_SIZEOF(SLdrDSP, 0x990);
