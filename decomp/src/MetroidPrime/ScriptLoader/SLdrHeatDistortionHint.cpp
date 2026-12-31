// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrHeatDistortionHint.hpp"

SLdrHeatDistortionHint::SLdrHeatDistortionHint()
: x8_(0.003f)
, xc_(10)
, x10_(5.0f)
, x14_(7.0f)
, x18_(false) {}

SLdrHeatDistortionHint::~SLdrHeatDistortionHint() {}

void SLdrHeatDistortionHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrHeatDistortionHint::Load(SLdrHeatDistortionHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x90c35f0d:
      to.x8_ = in.ReadReal32();
      break;
    case 0x1099a4ea:
      to.xc_ = in.ReadInt32();
      break;
    case 0x4bbebfe9:
      to.x10_ = in.ReadReal32();
      break;
    case 0xe108daf1:
      to.x14_ = in.ReadReal32();
      break;
    case 0x27944e51:
      to.x18_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrHeatDistortionHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrHeatDistortionHint::DeepCopyTo(const SLdrHeatDistortionHint& from, SLdrHeatDistortionHint& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
}

SLdrHeatDistortionHint SLdrHeatDistortionHint::MakeCopy(const SLdrHeatDistortionHint& from) {
  SLdrHeatDistortionHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrHeatDistortionHint);
