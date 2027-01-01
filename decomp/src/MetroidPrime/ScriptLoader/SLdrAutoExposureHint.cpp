// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAutoExposureHint.hpp"

SLdrAutoExposureHint::SLdrAutoExposureHint()
: x8_(0)
, xc_(0.0f)
, x10_(-24.0f)
, x14_(24.0f)
, x18_(0.5f)
, x1c_(32.0f)
, mAutoExposureFluidVisibilityEnum(ELdrAutoExposureFluidVisibilityEnum(0)) {}

SLdrAutoExposureHint::~SLdrAutoExposureHint() {}

void SLdrAutoExposureHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAutoExposureHint::Load(SLdrAutoExposureHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x590d6843:
      to.x8_ = in.ReadInt32();
      break;
    case 0x038f85da:
      to.xc_ = in.ReadReal32();
      break;
    case 0x682f8a1f:
      to.x10_ = in.ReadReal32();
      break;
    case 0x839d334c:
      to.x14_ = in.ReadReal32();
      break;
    case 0xb9f6606a:
      to.x18_ = in.ReadReal32();
      break;
    case 0x3dace129:
      to.x1c_ = in.ReadReal32();
      break;
    case 0xa9aef33e:
      to.mAutoExposureFluidVisibilityEnum = LdrToEnum_AutoExposureFluidVisibilityEnum(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAutoExposureHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAutoExposureHint::DeepCopyTo(const SLdrAutoExposureHint& from, SLdrAutoExposureHint& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
  to.mAutoExposureFluidVisibilityEnum = from.mAutoExposureFluidVisibilityEnum;
}

SLdrAutoExposureHint SLdrAutoExposureHint::MakeCopy(const SLdrAutoExposureHint& from) {
  SLdrAutoExposureHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAutoExposureHint);
