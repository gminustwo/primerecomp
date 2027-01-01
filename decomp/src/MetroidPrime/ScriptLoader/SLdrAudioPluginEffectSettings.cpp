// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectSettings.hpp"

SLdrAudioPluginEffectSettings::SLdrAudioPluginEffectSettings()
: mAcousticEffectType(ELdrAcousticEffectType(1))
, x63c_(false) {}

SLdrAudioPluginEffectSettings::~SLdrAudioPluginEffectSettings() {}

void SLdrAudioPluginEffectSettings::Load(SLdrAudioPluginEffectSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x169b39b1:
      SLdrReverbSettings::Load(to.mReverbSettings, in, context);
      break;
    case 0x8b40a340:
      SLdrReverbI3DL2Settings::Load(to.mReverbI3DL2Settings, in, context);
      break;
    case 0x17cb2f6d:
      SLdrDelaySettings::Load(to.mDelaySettings, in, context);
      break;
    case 0xdbc769de:
      SLdrBiquadFilterSettings::Load(to.mBiquadFilterSettings, in, context);
      break;
    case 0x1b8d796f:
      SLdrCompressorSettings::Load(to.mCompressorSettings, in, context);
      break;
    case 0x3c14142a:
      SLdrSoundLevelMeterSettings::Load(to.mSoundLevelMeterSettings, in, context);
      break;
    case 0x9128d722:
      SLdrLimiterSettings::Load(to.mLimiterSettings, in, context);
      break;
    case 0x9f05cae2:
      SLdrInterAuralCrosstalkSettings::Load(to.mInterAuralCrosstalkSettings, in, context);
      break;
    case 0xf966905e:
      to.mAcousticEffectType = LdrToEnum_AcousticEffectType(in);
      break;
    case 0x372b8146:
      to.x63c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x169b39b1:
      size += SLdrReverbSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x8b40a340:
      size += SLdrReverbI3DL2Settings::CalculateAllocatedMemorySize(in);
      break;
    case 0x17cb2f6d:
      size += SLdrDelaySettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xdbc769de:
      size += SLdrBiquadFilterSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x1b8d796f:
      size += SLdrCompressorSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x3c14142a:
      size += SLdrSoundLevelMeterSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x9128d722:
      size += SLdrLimiterSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x9f05cae2:
      size += SLdrInterAuralCrosstalkSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioPluginEffectSettings::DeepCopyTo(const SLdrAudioPluginEffectSettings& from, SLdrAudioPluginEffectSettings& to) {
  SLdrReverbSettings::DeepCopyTo(from.mReverbSettings, to.mReverbSettings);
  SLdrReverbI3DL2Settings::DeepCopyTo(from.mReverbI3DL2Settings, to.mReverbI3DL2Settings);
  SLdrDelaySettings::DeepCopyTo(from.mDelaySettings, to.mDelaySettings);
  SLdrBiquadFilterSettings::DeepCopyTo(from.mBiquadFilterSettings, to.mBiquadFilterSettings);
  SLdrCompressorSettings::DeepCopyTo(from.mCompressorSettings, to.mCompressorSettings);
  SLdrSoundLevelMeterSettings::DeepCopyTo(from.mSoundLevelMeterSettings, to.mSoundLevelMeterSettings);
  SLdrLimiterSettings::DeepCopyTo(from.mLimiterSettings, to.mLimiterSettings);
  SLdrInterAuralCrosstalkSettings::DeepCopyTo(from.mInterAuralCrosstalkSettings, to.mInterAuralCrosstalkSettings);
  to.mAcousticEffectType = from.mAcousticEffectType;
  to.x63c_ = from.x63c_;
}

SLdrAudioPluginEffectSettings SLdrAudioPluginEffectSettings::MakeCopy(const SLdrAudioPluginEffectSettings& from) {
  SLdrAudioPluginEffectSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
