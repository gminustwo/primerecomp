// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneData.hpp"

SLdrToneData::SLdrToneData()
: x30_(0.003f)
, x34_(false)
, x35_(false) {}

SLdrToneData::~SLdrToneData() {}

void SLdrToneData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrToneData::Load(SLdrToneData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe23529b4:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x2a185eb5:
      to.x30_ = in.ReadReal32();
      break;
    case 0x1d587825:
      to.x34_ = in.ReadBool();
      break;
    case 0x87369415:
      to.x35_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe23529b4:
      NScriptLoader::AddListSize< SLdrToneTapHoldPair >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrToneData::DeepCopyTo(const SLdrToneData& from, SLdrToneData& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x35_ = from.x35_;
}

SLdrToneData SLdrToneData::MakeCopy(const SLdrToneData& from) {
  SLdrToneData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrToneData);
