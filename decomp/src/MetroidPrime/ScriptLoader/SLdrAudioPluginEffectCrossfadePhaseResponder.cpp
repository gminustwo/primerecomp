// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectCrossfadePhaseResponder.hpp"

SLdrAudioPluginEffectCrossfadePhaseResponder::SLdrAudioPluginEffectCrossfadePhaseResponder()
: xc8_(true)
, xc9_(true)
, xca_(true) {}

SLdrAudioPluginEffectCrossfadePhaseResponder::~SLdrAudioPluginEffectCrossfadePhaseResponder() {}

void SLdrAudioPluginEffectCrossfadePhaseResponder::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioPluginEffectCrossfadePhaseResponder::Load(SLdrAudioPluginEffectCrossfadePhaseResponder& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1c304be6:
      SLdrAudioCrossfadeSettings::Load(to.x8_, in, context);
      break;
    case 0xbd760c87:
      SLdrAudioCrossfadeSettings::Load(to.x48_, in, context);
      break;
    case 0x26d4ef75:
      SLdrAudioCrossfadeSettings::Load(to.x88_, in, context);
      break;
    case 0xce76f5dc:
      to.xc8_ = in.ReadBool();
      break;
    case 0x59a199cf:
      to.xc9_ = in.ReadBool();
      break;
    case 0x3c8edab1:
      to.xca_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectCrossfadePhaseResponder::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1c304be6:
      size += SLdrAudioCrossfadeSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0xbd760c87:
      size += SLdrAudioCrossfadeSettings::CalculateAllocatedMemorySize(in);
      break;
    case 0x26d4ef75:
      size += SLdrAudioCrossfadeSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioPluginEffectCrossfadePhaseResponder::DeepCopyTo(const SLdrAudioPluginEffectCrossfadePhaseResponder& from, SLdrAudioPluginEffectCrossfadePhaseResponder& to) {
  SLdrAudioCrossfadeSettings::DeepCopyTo(from.x8_, to.x8_);
  SLdrAudioCrossfadeSettings::DeepCopyTo(from.x48_, to.x48_);
  SLdrAudioCrossfadeSettings::DeepCopyTo(from.x88_, to.x88_);
  to.xc8_ = from.xc8_;
  to.xc9_ = from.xc9_;
  to.xca_ = from.xca_;
}

SLdrAudioPluginEffectCrossfadePhaseResponder SLdrAudioPluginEffectCrossfadePhaseResponder::MakeCopy(const SLdrAudioPluginEffectCrossfadePhaseResponder& from) {
  SLdrAudioPluginEffectCrossfadePhaseResponder copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioPluginEffectCrossfadePhaseResponder);
