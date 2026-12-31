// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDSP.hpp"

SLdrDSP::SLdrDSP()
: mAudioAuxBus(ELdrAudioAuxBus(0))
, x97c_(0)
, mEffectProcessor(ELdrEffectProcessor(0))
, mAudioEffectSplineType(ELdrAudioEffectSplineType(0))
, mAcousticEffectType(ELdrAcousticEffectType(0))
, x98c_(false)
, x98d_(false)
, x98e_(false) {}

SLdrDSP::~SLdrDSP() {}

void SLdrDSP::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDSP::Load(SLdrDSP& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b860315:
      SLdrAcousticBounds::Load(to.mAcousticBounds, in, context);
      break;
    case 0x1c33f167:
      SLdrChannelContributionModifiers::Load(to.mChannelContributionModifiers, in, context);
      break;
    case 0x78e88dd4:
      SLdrReverbSettings::Load(to.mReverbSettings, in, context);
      break;
    case 0xee0e5bab:
      SLdrChorusSettings::Load(to.mChorusSettings, in, context);
      break;
    case 0xdb9679c1:
      SLdrDelaySettings::Load(to.mDelaySettings, in, context);
      break;
    case 0x1ec8b4a1:
      SLdrReverbI3DL2Settings::Load(to.mReverbI3DL2Settings, in, context);
      break;
    case 0x345f9e1f:
      SLdrOverdriveSettings::Load(to.mOverdriveSettings, in, context);
      break;
    case 0x4e91bc2b:
      SLdrPitchshiftSettings::Load(to.mPitchshiftSettings, in, context);
      break;
    case 0xc36d7e45:
      SLdrCompressorSettings::Load(to.mCompressorSettings, in, context);
      break;
    case 0x0001a9d2:
      SLdrFlangerSettings::Load(to.mFlangerSettings, in, context);
      break;
    case 0xd415471d:
      SLdrBiquadFilterSettings::Load(to.mBiquadFilterSettings, in, context);
      break;
    case 0xed63380e:
      SLdrSoundLevelMeterSettings::Load(to.mSoundLevelMeterSettings, in, context);
      break;
    case 0xc7af6c65:
      SLdrLimiterSettings::Load(to.mLimiterSettings, in, context);
      break;
    case 0x254a6ecd:
      to.mAudioAuxBus = LdrToEnum_AudioAuxBus(in);
      break;
    case 0x66b463f1:
      to.x97c_ = in.ReadUint32();
      break;
    case 0x530ce028:
      to.mEffectProcessor = LdrToEnum_EffectProcessor(in);
      break;
    case 0xfa1b6c24:
      to.mAudioEffectSplineType = LdrToEnum_AudioEffectSplineType(in);
      break;
    case 0xe7dbf3ee:
      to.mAcousticEffectType = LdrToEnum_AcousticEffectType(in);
      break;
    case 0x5ce893cd:
      to.x98c_ = in.ReadBool();
      break;
    case 0x5b4d28f0:
      to.x98d_ = in.ReadBool();
      break;
    case 0x066e63e6:
      to.x98e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDSP::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1b860315:
      size += SLdrAcousticBounds::CalculateAllocatedMemorySize(in);
      break;
    case 0x1c33f167:
      size += SLdrChannelContributionModifiers::CalculateAllocatedMemorySize(in);
      break;
    case 0x78e88dd4:
      size += SLdrReverbSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xee0e5bab:
      size += SLdrChorusSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xdb9679c1:
      size += SLdrDelaySettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x1ec8b4a1:
      size += SLdrReverbI3DL2Settings::CalculateAllocatedMemorySize(in);
      break;
    case 0x345f9e1f:
      size += SLdrOverdriveSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x4e91bc2b:
      size += SLdrPitchshiftSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xc36d7e45:
      size += SLdrCompressorSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x0001a9d2:
      size += SLdrFlangerSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xd415471d:
      size += SLdrBiquadFilterSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xed63380e:
      size += SLdrSoundLevelMeterSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xc7af6c65:
      size += SLdrLimiterSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrDSP::DeepCopyTo(const SLdrDSP& from, SLdrDSP& to) {
  SLdrAcousticBounds::DeepCopyTo(from.mAcousticBounds, to.mAcousticBounds);
  SLdrChannelContributionModifiers::DeepCopyTo(from.mChannelContributionModifiers, to.mChannelContributionModifiers);
  SLdrReverbSettings::DeepCopyTo(from.mReverbSettings, to.mReverbSettings);
  SLdrChorusSettings::DeepCopyTo(from.mChorusSettings, to.mChorusSettings);
  SLdrDelaySettings::DeepCopyTo(from.mDelaySettings, to.mDelaySettings);
  SLdrReverbI3DL2Settings::DeepCopyTo(from.mReverbI3DL2Settings, to.mReverbI3DL2Settings);
  SLdrOverdriveSettings::DeepCopyTo(from.mOverdriveSettings, to.mOverdriveSettings);
  SLdrPitchshiftSettings::DeepCopyTo(from.mPitchshiftSettings, to.mPitchshiftSettings);
  SLdrCompressorSettings::DeepCopyTo(from.mCompressorSettings, to.mCompressorSettings);
  SLdrFlangerSettings::DeepCopyTo(from.mFlangerSettings, to.mFlangerSettings);
  SLdrBiquadFilterSettings::DeepCopyTo(from.mBiquadFilterSettings, to.mBiquadFilterSettings);
  SLdrSoundLevelMeterSettings::DeepCopyTo(from.mSoundLevelMeterSettings, to.mSoundLevelMeterSettings);
  SLdrLimiterSettings::DeepCopyTo(from.mLimiterSettings, to.mLimiterSettings);
  to.mAudioAuxBus = from.mAudioAuxBus;
  to.x97c_ = from.x97c_;
  to.mEffectProcessor = from.mEffectProcessor;
  to.mAudioEffectSplineType = from.mAudioEffectSplineType;
  to.mAcousticEffectType = from.mAcousticEffectType;
  to.x98c_ = from.x98c_;
  to.x98d_ = from.x98d_;
  to.x98e_ = from.x98e_;
}

SLdrDSP SLdrDSP::MakeCopy(const SLdrDSP& from) {
  SLdrDSP copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDSP);
