// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusIdSettingsPair.hpp"

SLdrAudioBusIdSettingsPair::SLdrAudioBusIdSettingsPair()
: x0_(CObjectId::Invalid())
, x10_(1) {}

SLdrAudioBusIdSettingsPair::~SLdrAudioBusIdSettingsPair() {}

void SLdrAudioBusIdSettingsPair::Load(SLdrAudioBusIdSettingsPair& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0a0d03df:
      to.x0_ = CObjectId(in);
      break;
    case 0xca1cee3f:
      to.x10_ = in.ReadUint8();
      break;
    case 0x6c63d494:
      SLdrAudioBusSettings::Load(to.mAudioBusSettings, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusIdSettingsPair::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6c63d494:
      size += SLdrAudioBusSettings::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusIdSettingsPair::DeepCopyTo(const SLdrAudioBusIdSettingsPair& from, SLdrAudioBusIdSettingsPair& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  SLdrAudioBusSettings::DeepCopyTo(from.mAudioBusSettings, to.mAudioBusSettings);
}

SLdrAudioBusIdSettingsPair SLdrAudioBusIdSettingsPair::MakeCopy(const SLdrAudioBusIdSettingsPair& from) {
  SLdrAudioBusIdSettingsPair copy;
  DeepCopyTo(from, copy);
  return copy;
}
