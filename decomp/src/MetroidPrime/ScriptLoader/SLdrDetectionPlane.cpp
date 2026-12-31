// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrDetectionPlane.hpp"

SLdrDetectionPlane::SLdrDetectionPlane()
: x8_(false)
, x9_(false) {}

SLdrDetectionPlane::~SLdrDetectionPlane() {}

void SLdrDetectionPlane::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrDetectionPlane::Load(SLdrDetectionPlane& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8ea8e3c6:
      to.x8_ = in.ReadBool();
      break;
    case 0x7011596b:
      to.x9_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrDetectionPlane::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrDetectionPlane::DeepCopyTo(const SLdrDetectionPlane& from, SLdrDetectionPlane& to) {
  to.x8_ = from.x8_;
  to.x9_ = from.x9_;
}

SLdrDetectionPlane SLdrDetectionPlane::MakeCopy(const SLdrDetectionPlane& from) {
  SLdrDetectionPlane copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrDetectionPlane);
