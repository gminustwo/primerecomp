// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTonemap.hpp"

SLdrTonemap::SLdrTonemap()
: x8_(0)
, xc_(9.0f)
, x10_(0.25f)
, x14_(0.0f)
, x18_(0.0f)
, x1c_(0.0f) {}

SLdrTonemap::~SLdrTonemap() {}

void SLdrTonemap::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTonemap::Load(SLdrTonemap& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xc35bbdcf:
      to.x8_ = in.ReadInt32();
      break;
    case 0x44a2e298:
      to.xc_ = in.ReadReal32();
      break;
    case 0x34bb937d:
      to.x10_ = in.ReadReal32();
      break;
    case 0x3373d845:
      to.x14_ = in.ReadReal32();
      break;
    case 0x49ee7747:
      to.x18_ = in.ReadReal32();
      break;
    case 0x295132dd:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTonemap::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTonemap::DeepCopyTo(const SLdrTonemap& from, SLdrTonemap& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrTonemap SLdrTonemap::MakeCopy(const SLdrTonemap& from) {
  SLdrTonemap copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTonemap);
