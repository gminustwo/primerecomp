// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusSettings.hpp"

SLdrAudioBusSettings::SLdrAudioBusSettings()
: x0_(rstl::string_l(""))
, x18_(rstl::string_l(""))
, x30_(50)
, x34_(0.0f)
, x38_(0.0f)
, x3c_(0)
, x40_(false)
, x41_(false)
, x42_(false) {}

SLdrAudioBusSettings::~SLdrAudioBusSettings() {}

void SLdrAudioBusSettings::Load(SLdrAudioBusSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3c20a5aa:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0xcec35d06:
      to.x18_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x5880b788:
      to.x30_ = in.ReadInt32();
      break;
    case 0x5b66fcc2:
      to.x34_ = in.ReadReal32();
      break;
    case 0xf235b7ae:
      to.x38_ = in.ReadReal32();
      break;
    case 0x5454789d:
      to.x3c_ = in.ReadUint32();
      break;
    case 0xa1c86e48:
      to.x40_ = in.ReadBool();
      break;
    case 0x28bd989b:
      to.x41_ = in.ReadBool();
      break;
    case 0x38caf3b8:
      to.x42_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAudioBusSettings::DeepCopyTo(const SLdrAudioBusSettings& from, SLdrAudioBusSettings& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  NScriptLoader::DeepCopy(from.x18_, to.x18_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x41_ = from.x41_;
  to.x42_ = from.x42_;
}

SLdrAudioBusSettings SLdrAudioBusSettings::MakeCopy(const SLdrAudioBusSettings& from) {
  SLdrAudioBusSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
