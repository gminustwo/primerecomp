// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogVolumeTileOptions.hpp"

SLdrFogVolumeTileOptions::SLdrFogVolumeTileOptions()
: x0_(false)
, x1_(false)
, x2_(false) {}

SLdrFogVolumeTileOptions::~SLdrFogVolumeTileOptions() {}

void SLdrFogVolumeTileOptions::Load(SLdrFogVolumeTileOptions& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5804e374:
      to.x0_ = in.ReadBool();
      break;
    case 0xc0df204d:
      to.x1_ = in.ReadBool();
      break;
    case 0x0720ea98:
      to.x2_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogVolumeTileOptions::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFogVolumeTileOptions::DeepCopyTo(const SLdrFogVolumeTileOptions& from, SLdrFogVolumeTileOptions& to) {
  to.x0_ = from.x0_;
  to.x1_ = from.x1_;
  to.x2_ = from.x2_;
}

SLdrFogVolumeTileOptions SLdrFogVolumeTileOptions::MakeCopy(const SLdrFogVolumeTileOptions& from) {
  SLdrFogVolumeTileOptions copy;
  DeepCopyTo(from, copy);
  return copy;
}
