// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLightGoboRadialAnim.hpp"

SLdrLightGoboRadialAnim::SLdrLightGoboRadialAnim()
: x0_(CColor4f(0.0f, 0.0f, 0.0f, 1.0f))
, x10_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x20_(2.5f)
, x24_(0)
, x28_(0.5f)
, x2c_(0.05f)
, x30_(1.0f)
, x34_(0.05f)
, x38_(0.05f)
, x3c_(1.0f) {}

SLdrLightGoboRadialAnim::~SLdrLightGoboRadialAnim() {}

void SLdrLightGoboRadialAnim::Load(SLdrLightGoboRadialAnim& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb6a3cf5e:
      to.x0_ = CColor4f(in);
      break;
    case 0xb2c61954:
      to.x10_ = CColor4f(in);
      break;
    case 0x03a1397e:
      to.x20_ = in.ReadReal32();
      break;
    case 0x4bcb615d:
      to.x24_ = in.ReadUint32();
      break;
    case 0xe30811c9:
      to.x28_ = in.ReadReal32();
      break;
    case 0x2f821f00:
      to.x2c_ = in.ReadReal32();
      break;
    case 0x1c81457d:
      to.x30_ = in.ReadReal32();
      break;
    case 0xbd9bb535:
      to.x34_ = in.ReadReal32();
      break;
    case 0xa2d6df35:
      to.x38_ = in.ReadReal32();
      break;
    case 0x65feb91a:
      to.x3c_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLightGoboRadialAnim::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLightGoboRadialAnim::DeepCopyTo(const SLdrLightGoboRadialAnim& from, SLdrLightGoboRadialAnim& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x24_ = from.x24_;
  to.x28_ = from.x28_;
  to.x2c_ = from.x2c_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x3c_ = from.x3c_;
}

SLdrLightGoboRadialAnim SLdrLightGoboRadialAnim::MakeCopy(const SLdrLightGoboRadialAnim& from) {
  SLdrLightGoboRadialAnim copy;
  DeepCopyTo(from, copy);
  return copy;
}
