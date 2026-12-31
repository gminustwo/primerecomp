// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSkybox.hpp"

SLdrSkybox::SLdrSkybox()
: x8_(CObjectId::Invalid())
, x18_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x28_(1.0f) {}

SLdrSkybox::~SLdrSkybox() {}

void SLdrSkybox::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrSkybox::Load(SLdrSkybox& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x387bb786:
      to.x8_ = CObjectId(in);
      break;
    case 0x34184350:
      to.x18_ = CColor4f(in);
      break;
    case 0x63328a04:
      to.x28_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSkybox::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSkybox::DeepCopyTo(const SLdrSkybox& from, SLdrSkybox& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
}

SLdrSkybox SLdrSkybox::MakeCopy(const SLdrSkybox& from) {
  SLdrSkybox copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrSkybox);
