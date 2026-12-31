// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandSpoofer.hpp"

SLdrControlCommandSpoofer::SLdrControlCommandSpoofer()
: x30_(true)
, x31_(true)
, x32_(false)
, x33_(true)
, x34_(true) {}

SLdrControlCommandSpoofer::~SLdrControlCommandSpoofer() {}

void SLdrControlCommandSpoofer::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrControlCommandSpoofer::Load(SLdrControlCommandSpoofer& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d7db2c6:
      NScriptLoader::LoadStructures(to.x8_, in, context);
      break;
    case 0x44466dda:
      to.x30_ = in.ReadBool();
      break;
    case 0x83334db3:
      to.x31_ = in.ReadBool();
      break;
    case 0x6dd7c5b2:
      to.x32_ = in.ReadBool();
      break;
    case 0x42544f06:
      to.x33_ = in.ReadBool();
      break;
    case 0x5a050714:
      to.x34_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandSpoofer::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2d7db2c6:
      NScriptLoader::AddListSize< SLdrControlCommandSpoof >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandSpoofer::DeepCopyTo(const SLdrControlCommandSpoofer& from, SLdrControlCommandSpoofer& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x30_ = from.x30_;
  to.x31_ = from.x31_;
  to.x32_ = from.x32_;
  to.x33_ = from.x33_;
  to.x34_ = from.x34_;
}

SLdrControlCommandSpoofer SLdrControlCommandSpoofer::MakeCopy(const SLdrControlCommandSpoofer& from) {
  SLdrControlCommandSpoofer copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrControlCommandSpoofer);
