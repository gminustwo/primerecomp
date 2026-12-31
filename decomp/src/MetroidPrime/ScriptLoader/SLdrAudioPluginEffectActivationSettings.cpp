// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioPluginEffectActivationSettings.hpp"

SLdrAudioPluginEffectActivationSettings::SLdrAudioPluginEffectActivationSettings()
: x0_(0.0f)
, x4_(0.0f)
, x8_(false)
, x9_(false) {}

SLdrAudioPluginEffectActivationSettings::~SLdrAudioPluginEffectActivationSettings() {}

void SLdrAudioPluginEffectActivationSettings::Load(SLdrAudioPluginEffectActivationSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x56d0425c:
      to.x0_ = in.ReadReal32();
      break;
    case 0x6f30ae7f:
      to.x4_ = in.ReadReal32();
      break;
    case 0xdf7eccae:
      to.x8_ = in.ReadBool();
      break;
    case 0x3e356e1b:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioPluginEffectActivationSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioPluginEffectActivationSettings::DeepCopyTo(const SLdrAudioPluginEffectActivationSettings& from, SLdrAudioPluginEffectActivationSettings& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrAudioPluginEffectActivationSettings SLdrAudioPluginEffectActivationSettings::MakeCopy(const SLdrAudioPluginEffectActivationSettings& from) {
  SLdrAudioPluginEffectActivationSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
