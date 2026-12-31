// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFogDynamicAttributes.hpp"

SLdrFogDynamicAttributes::SLdrFogDynamicAttributes()
: x0_(0)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrFogDynamicAttributes::~SLdrFogDynamicAttributes() {}

void SLdrFogDynamicAttributes::Load(SLdrFogDynamicAttributes& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x27493deb:
      to.x0_ = in.ReadUint32();
      break;
    case 0xf7715960:
      to.x4_ = in.ReadBool();
      break;
    case 0x37b52cc4:
      to.x5_ = in.ReadBool();
      break;
    case 0x6d92b37a:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFogDynamicAttributes::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFogDynamicAttributes::DeepCopyTo(const SLdrFogDynamicAttributes& from, SLdrFogDynamicAttributes& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrFogDynamicAttributes SLdrFogDynamicAttributes::MakeCopy(const SLdrFogDynamicAttributes& from) {
  SLdrFogDynamicAttributes copy;
  DeepCopyTo(from, copy);
  return copy;
}
