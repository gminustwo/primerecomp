// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAudioBusDriver.hpp"

SLdrAudioBusDriver::SLdrAudioBusDriver()
: x30_(true) {}

SLdrAudioBusDriver::~SLdrAudioBusDriver() {}

void SLdrAudioBusDriver::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAudioBusDriver::Load(SLdrAudioBusDriver& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8144c07:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x88cbb6fc:
      to.x30_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAudioBusDriver::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd8144c07:
      NScriptLoader::AddListSize< SLdrAudioBusDriverSettings >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAudioBusDriver::DeepCopyTo(const SLdrAudioBusDriver& from, SLdrAudioBusDriver& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
}

SLdrAudioBusDriver SLdrAudioBusDriver::MakeCopy(const SLdrAudioBusDriver& from) {
  SLdrAudioBusDriver copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAudioBusDriver);
