// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCreditsEntry.hpp"

SLdrCreditsEntry::SLdrCreditsEntry()
: x0_(rstl::string_l("<CHANGE ME>"))
, mCreditsStyle(ELdrCreditsStyle(0))
, x1c_(0.0f) {}

SLdrCreditsEntry::~SLdrCreditsEntry() {}

void SLdrCreditsEntry::Load(SLdrCreditsEntry& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x69d302a5:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x089baecf:
      to.mCreditsStyle = LdrToEnum_CreditsStyle(in);
      break;
    case 0x01e02379:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCreditsEntry::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCreditsEntry::DeepCopyTo(const SLdrCreditsEntry& from, SLdrCreditsEntry& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.mCreditsStyle = from.mCreditsStyle;
  to.x1c_ = from.x1c_;
}

SLdrCreditsEntry SLdrCreditsEntry::MakeCopy(const SLdrCreditsEntry& from) {
  SLdrCreditsEntry copy;
  DeepCopyTo(from, copy);
  return copy;
}
