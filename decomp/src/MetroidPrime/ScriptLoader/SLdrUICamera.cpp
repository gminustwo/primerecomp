// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrUICamera.hpp"

SLdrUICamera::SLdrUICamera()
: x8_(8.0f)
, xc_(-8.0f)
, x10_(4.5f)
, x14_(-4.5f)
, x18_(0.57173f)
, x1c_(31.57173f) {}

SLdrUICamera::~SLdrUICamera() {}

void SLdrUICamera::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrUICamera::Load(SLdrUICamera& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2c03fb9e:
      to.x8_ = in.ReadReal32();
      break;
    case 0x0f50ac59:
      to.xc_ = in.ReadReal32();
      break;
    case 0x0134186a:
      to.x10_ = in.ReadReal32();
      break;
    case 0x9ac29a68:
      to.x14_ = in.ReadReal32();
      break;
    case 0xcd820da1:
      to.x18_ = in.ReadReal32();
      break;
    case 0x842bb07e:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrUICamera::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrUICamera::DeepCopyTo(const SLdrUICamera& from, SLdrUICamera& to) {
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrUICamera SLdrUICamera::MakeCopy(const SLdrUICamera& from) {
  SLdrUICamera copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrUICamera);
