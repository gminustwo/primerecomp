// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioOutputEffects.hpp"

SLdrAudioOutputEffects::SLdrAudioOutputEffects() {}

SLdrAudioOutputEffects::~SLdrAudioOutputEffects() {}

void SLdrAudioOutputEffects::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioOutputEffects::Load(SLdrAudioOutputEffects& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4ebf4649:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0xf482478b:
      NScriptLoader::LoadStructures(to.x30_, in, context);
      break;
    case 0x4ec9ff83:
      NScriptLoader::LoadStructures(to.x58_, in, context);
      break;
    case 0x223a7152:
      NScriptLoader::LoadStructures(to.x80_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioOutputEffects::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4ebf4649:
      NScriptLoader::AddListSize< SLdrAudioPluginEffectSettings >(size, in);
      break;
    case 0xf482478b:
      NScriptLoader::AddListSize< SLdrAudioPluginEffectSettings >(size, in);
      break;
    case 0x4ec9ff83:
      NScriptLoader::AddListSize< SLdrAudioPluginEffectSettings >(size, in);
      break;
    case 0x223a7152:
      NScriptLoader::AddListSize< SLdrAudioPluginEffectSettings >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioOutputEffects::DeepCopyTo(const SLdrAudioOutputEffects& from, SLdrAudioOutputEffects& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  NScriptLoader::DeepCopy(from.x30_, to.x30_);
  NScriptLoader::DeepCopy(from.x58_, to.x58_);
  NScriptLoader::DeepCopy(from.x80_, to.x80_);
}

SLdrAudioOutputEffects SLdrAudioOutputEffects::MakeCopy(const SLdrAudioOutputEffects& from) {
  SLdrAudioOutputEffects copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioOutputEffects);
