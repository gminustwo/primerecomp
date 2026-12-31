// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectedShadowBlob.hpp"

SLdrProjectedShadowBlob::SLdrProjectedShadowBlob()
: x8_(CObjectId::Invalid())
, x18_(1.0f)
, x1c_(1.0f)
, x20_(1e+01f)
, x24_(0.1f) {}

SLdrProjectedShadowBlob::~SLdrProjectedShadowBlob() {}

void SLdrProjectedShadowBlob::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrProjectedShadowBlob::Load(SLdrProjectedShadowBlob& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x087abc4d:
      to.x8_ = CObjectId(in);
      break;
    case 0x76632345:
      to.x18_ = in.ReadReal32();
      break;
    case 0x0b23e9e3:
      to.x1c_ = in.ReadReal32();
      break;
    case 0x09cc4380:
      to.x20_ = in.ReadReal32();
      break;
    case 0x89221a44:
      to.x24_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectedShadowBlob::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectedShadowBlob::DeepCopyTo(const SLdrProjectedShadowBlob& from, SLdrProjectedShadowBlob& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
}

SLdrProjectedShadowBlob SLdrProjectedShadowBlob::MakeCopy(const SLdrProjectedShadowBlob& from) {
  SLdrProjectedShadowBlob copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrProjectedShadowBlob);
