// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFakePlayerControls.hpp"

SLdrFakePlayerControls::SLdrFakePlayerControls()
: x8_(1e+01f)
, xc_(3e+01f)
, x10_(0.25f)
, x14_(0.5f) {}

SLdrFakePlayerControls::~SLdrFakePlayerControls() {}

void SLdrFakePlayerControls::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFakePlayerControls::Load(SLdrFakePlayerControls& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0720d40b:
      to.x8_ = in.ReadReal32();
      break;
    case 0xe1ac6a58:
      to.xc_ = in.ReadReal32();
      break;
    case 0xc81bbd2a:
      to.x10_ = in.ReadReal32();
      break;
    case 0x286170b3:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFakePlayerControls::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFakePlayerControls::DeepCopyTo(const SLdrFakePlayerControls& from, SLdrFakePlayerControls& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrFakePlayerControls SLdrFakePlayerControls::MakeCopy(const SLdrFakePlayerControls& from) {
  SLdrFakePlayerControls copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFakePlayerControls);
