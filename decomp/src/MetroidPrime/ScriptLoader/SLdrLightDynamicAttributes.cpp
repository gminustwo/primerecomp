// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightDynamicAttributes.hpp"

SLdrLightDynamicAttributes::SLdrLightDynamicAttributes()
: x0_(0.0f)
, x4_(false)
, x5_(false)
, x6_(false) {}

SLdrLightDynamicAttributes::~SLdrLightDynamicAttributes() {}

void SLdrLightDynamicAttributes::Load(SLdrLightDynamicAttributes& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xdd24b4b2:
      to.x0_ = in.ReadReal32();
      break;
    case 0x4440e44c:
      to.x4_ = in.ReadBool();
      break;
    case 0xc5e97577:
      to.x5_ = in.ReadBool();
      break;
    case 0x319a91c2:
      to.x6_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightDynamicAttributes::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightDynamicAttributes::DeepCopyTo(const SLdrLightDynamicAttributes& from, SLdrLightDynamicAttributes& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x5_ = from.x5_;
  to.x6_ = from.x6_;
}

SLdrLightDynamicAttributes SLdrLightDynamicAttributes::MakeCopy(const SLdrLightDynamicAttributes& from) {
  SLdrLightDynamicAttributes copy;
  DeepCopyTo(from, copy);
  return copy;
}
