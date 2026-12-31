// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScannable.hpp"

SLdrScannable::SLdrScannable()
: x8_(rstl::string_l("Scan_DefaultText"))
, x20_(1.0f) {}

SLdrScannable::~SLdrScannable() {}

void SLdrScannable::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScannable::Load(SLdrScannable& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdf6bd6d6:
      to.x8_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x07133c2a:
      to.x20_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScannable::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScannable::DeepCopyTo(const SLdrScannable& from, SLdrScannable& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  to.x20_ = from.x20_;
}

SLdrScannable SLdrScannable::MakeCopy(const SLdrScannable& from) {
  SLdrScannable copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScannable);
