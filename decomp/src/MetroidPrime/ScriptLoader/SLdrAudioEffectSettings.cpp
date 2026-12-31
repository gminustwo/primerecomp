// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioEffectSettings.hpp"

SLdrAudioEffectSettings::SLdrAudioEffectSettings()
: x0_(rstl::string_l(""))
, x18_(rstl::string_l(""))
, x30_(-1)
, x34_(0.0f)
, x38_(0.0f) {}

SLdrAudioEffectSettings::~SLdrAudioEffectSettings() {}

void SLdrAudioEffectSettings::Load(SLdrAudioEffectSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb438130d:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x146af502:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x535f330f:
      to.x30_ = in.ReadInt32();
      break;
    case 0x9eae228d:
      to.x34_ = in.ReadReal32();
      break;
    case 0x9f63d005:
      to.x38_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioEffectSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioEffectSettings::DeepCopyTo(const SLdrAudioEffectSettings& from, SLdrAudioEffectSettings& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
}

SLdrAudioEffectSettings SLdrAudioEffectSettings::MakeCopy(const SLdrAudioEffectSettings& from) {
  SLdrAudioEffectSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
