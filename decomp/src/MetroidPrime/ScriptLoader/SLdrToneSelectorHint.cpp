// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrToneSelectorHint.hpp"

SLdrToneSelectorHint::SLdrToneSelectorHint()
: x8_(rstl::string_l(""))
, x20_(0) {}

SLdrToneSelectorHint::~SLdrToneSelectorHint() {}

void SLdrToneSelectorHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrToneSelectorHint::Load(SLdrToneSelectorHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xce723fb6:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x21eba2da:
      to.x20_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrToneSelectorHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrToneSelectorHint::DeepCopyTo(const SLdrToneSelectorHint& from, SLdrToneSelectorHint& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrToneSelectorHint SLdrToneSelectorHint::MakeCopy(const SLdrToneSelectorHint& from) {
  SLdrToneSelectorHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrToneSelectorHint);
