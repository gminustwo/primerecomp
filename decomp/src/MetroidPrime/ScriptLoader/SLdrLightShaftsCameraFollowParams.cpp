// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightShaftsCameraFollowParams.hpp"

SLdrLightShaftsCameraFollowParams::SLdrLightShaftsCameraFollowParams()
: x0_(4.0f)
, x4_(1e+02f)
, x8_(false) {}

SLdrLightShaftsCameraFollowParams::~SLdrLightShaftsCameraFollowParams() {}

void SLdrLightShaftsCameraFollowParams::Load(SLdrLightShaftsCameraFollowParams& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xde34f225:
      to.x0_ = in.ReadReal32();
      break;
    case 0x5760fa1a:
      to.x4_ = in.ReadReal32();
      break;
    case 0x5a2b2ef8:
      to.x8_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightShaftsCameraFollowParams::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightShaftsCameraFollowParams::DeepCopyTo(const SLdrLightShaftsCameraFollowParams& from, SLdrLightShaftsCameraFollowParams& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
}

SLdrLightShaftsCameraFollowParams SLdrLightShaftsCameraFollowParams::MakeCopy(const SLdrLightShaftsCameraFollowParams& from) {
  SLdrLightShaftsCameraFollowParams copy;
  DeepCopyTo(from, copy);
  return copy;
}
