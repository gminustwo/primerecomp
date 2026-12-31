// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightGoboAnim.hpp"

SLdrLightGoboAnim::SLdrLightGoboAnim()
: x0_(0)
, x4_(0)
, x8_(0)
, xc_(0)
, x10_(0)
, x14_(0)
, x18_(1.0f)
, x1c_(1.0f) {}

SLdrLightGoboAnim::~SLdrLightGoboAnim() {}

void SLdrLightGoboAnim::Load(SLdrLightGoboAnim& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x55c1e2d9:
      to.x0_ = in.ReadUint32();
      break;
    case 0xf147f70b:
      to.x4_ = in.ReadUint32();
      break;
    case 0x64fac786:
      to.x8_ = in.ReadUint32();
      break;
    case 0xac963e1a:
      to.xc_ = in.ReadUint32();
      break;
    case 0xc40d903d:
      to.x10_ = in.ReadUint32();
      break;
    case 0xad54f2ba:
      to.x14_ = in.ReadUint32();
      break;
    case 0x6020be54:
      to.x18_ = in.ReadReal32();
      break;
    case 0x0c5c3809:
      to.x1c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightGoboAnim::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightGoboAnim::DeepCopyTo(const SLdrLightGoboAnim& from, SLdrLightGoboAnim& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
  to.x18_ = from.x18_;
  to.x1c_ = from.x1c_;
}

SLdrLightGoboAnim SLdrLightGoboAnim::MakeCopy(const SLdrLightGoboAnim& from) {
  SLdrLightGoboAnim copy;
  DeepCopyTo(from, copy);
  return copy;
}
