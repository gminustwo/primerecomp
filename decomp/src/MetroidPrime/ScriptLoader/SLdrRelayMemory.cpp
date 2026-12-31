// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrRelayMemory.hpp"

SLdrRelayMemory::SLdrRelayMemory()
: x30_(0)
, x34_(0)
, x38_(0)
, x3c_(false) {}

SLdrRelayMemory::~SLdrRelayMemory() {}

void SLdrRelayMemory::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrRelayMemory::Load(SLdrRelayMemory& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x84266008:
      NScriptLoader::LoadValues(to.x8_, in, context);
      break;
    case 0x6506b164:
      to.x30_ = in.ReadUint32();
      break;
    case 0xf79485bd:
      to.x34_ = in.ReadUint32();
      break;
    case 0xf4f1a0b7:
      to.x38_ = in.ReadUint32();
      break;
    case 0x7be830fb:
      to.x3c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrRelayMemory::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x84266008:
      NScriptLoader::AddValuesSize< int >(size, in);
      in.SkipAhead(bytes);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrRelayMemory::DeepCopyTo(const SLdrRelayMemory& from, SLdrRelayMemory& to) {
  to.x8_ = from.x8_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
}

SLdrRelayMemory SLdrRelayMemory::MakeCopy(const SLdrRelayMemory& from) {
  SLdrRelayMemory copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrRelayMemory);
