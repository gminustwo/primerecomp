// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectCrossfadeSend.hpp"

SLdrAudioPluginEffectCrossfadeSend::SLdrAudioPluginEffectCrossfadeSend()
: x48_(true) {}

SLdrAudioPluginEffectCrossfadeSend::~SLdrAudioPluginEffectCrossfadeSend() {}

void SLdrAudioPluginEffectCrossfadeSend::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioPluginEffectCrossfadeSend::Load(SLdrAudioPluginEffectCrossfadeSend& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d7f6d81:
      SLdrAudioCrossfadeSettings::Load(to.mAudioCrossfadeSettings, in, context);
      break;
    case 0x708cc7a9:
      to.x48_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectCrossfadeSend::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d7f6d81:
      size += SLdrAudioCrossfadeSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioPluginEffectCrossfadeSend::DeepCopyTo(const SLdrAudioPluginEffectCrossfadeSend& from, SLdrAudioPluginEffectCrossfadeSend& to) {
  SLdrAudioCrossfadeSettings::DeepCopyTo(from.mAudioCrossfadeSettings, to.mAudioCrossfadeSettings);
  to.x48_ = from.x48_;
}

SLdrAudioPluginEffectCrossfadeSend SLdrAudioPluginEffectCrossfadeSend::MakeCopy(const SLdrAudioPluginEffectCrossfadeSend& from) {
  SLdrAudioPluginEffectCrossfadeSend copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioPluginEffectCrossfadeSend);
