// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSubtitle.hpp"

SLdrSubtitle::SLdrSubtitle()
: x0_(rstl::string_l("")) {}

SLdrSubtitle::~SLdrSubtitle() {}

void SLdrSubtitle::Load(SLdrSubtitle& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfd83b18c:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSubtitle::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSubtitle::DeepCopyTo(const SLdrSubtitle& from, SLdrSubtitle& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
}

SLdrSubtitle SLdrSubtitle::MakeCopy(const SLdrSubtitle& from) {
  SLdrSubtitle copy;
  DeepCopyTo(from, copy);
  return copy;
}
