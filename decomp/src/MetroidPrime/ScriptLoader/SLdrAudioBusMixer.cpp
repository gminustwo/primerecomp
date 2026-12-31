// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusMixer.hpp"

SLdrAudioBusMixer::SLdrAudioBusMixer()
: x30_(0.2f)
, x34_(0.2f)
, x38_(false) {}

SLdrAudioBusMixer::~SLdrAudioBusMixer() {}

void SLdrAudioBusMixer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioBusMixer::Load(SLdrAudioBusMixer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x44e56dcb:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x84976565:
      to.x30_ = in.ReadReal32();
      break;
    case 0xee2532c0:
      to.x34_ = in.ReadReal32();
      break;
    case 0x29584be3:
      to.x38_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusMixer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x44e56dcb:
      NScriptLoader::AddListSize< SLdrAudioBusIdSettingsPair >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusMixer::DeepCopyTo(const SLdrAudioBusMixer& from, SLdrAudioBusMixer& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
}

SLdrAudioBusMixer SLdrAudioBusMixer::MakeCopy(const SLdrAudioBusMixer& from) {
  SLdrAudioBusMixer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioBusMixer);
