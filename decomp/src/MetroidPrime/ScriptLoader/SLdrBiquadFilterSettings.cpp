// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrBiquadFilterSettings.hpp"

SLdrBiquadFilterSettings::SLdrBiquadFilterSettings()
: x0_(rstl::string_l(""))
, x18_(0) {}

SLdrBiquadFilterSettings::~SLdrBiquadFilterSettings() {}

void SLdrBiquadFilterSettings::Load(SLdrBiquadFilterSettings& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x01ee9f9c:
      to.x0_ = NScriptStringPool::read_pooled_string(in, context.GetStringPool());
      break;
    case 0x1e3f26d8:
      to.x18_ = in.ReadUint32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrBiquadFilterSettings::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrBiquadFilterSettings::DeepCopyTo(const SLdrBiquadFilterSettings& from, SLdrBiquadFilterSettings& to) {
  NScriptLoader::DeepCopy(from.x0_, to.x0_);
  to.x18_ = from.x18_;
}

SLdrBiquadFilterSettings SLdrBiquadFilterSettings::MakeCopy(const SLdrBiquadFilterSettings& from) {
  SLdrBiquadFilterSettings copy;
  DeepCopyTo(from, copy);
  return copy;
}
