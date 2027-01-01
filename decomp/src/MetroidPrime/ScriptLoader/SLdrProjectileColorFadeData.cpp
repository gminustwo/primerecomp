// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrProjectileColorFadeData.hpp"

SLdrProjectileColorFadeData::SLdrProjectileColorFadeData()
: x0_(CColor4f(1.0f, 1.0f, 1.0f, 0.0f))
, x10_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, x20_(CColor4f(1.0f, 1.0f, 1.0f, 0.0f))
, x30_(1e+01f)
, x34_(8e+01f)
, x38_(false)
, x39_(false)
, x3a_(false) {}

SLdrProjectileColorFadeData::~SLdrProjectileColorFadeData() {}

void SLdrProjectileColorFadeData::Load(SLdrProjectileColorFadeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe4bc4aff:
      to.x0_ = CColor4f(in);
      break;
    case 0xadab1dcb:
      to.x10_ = CColor4f(in);
      break;
    case 0x294dc894:
      to.x20_ = CColor4f(in);
      break;
    case 0xf033d30b:
      to.x30_ = in.ReadReal32();
      break;
    case 0x68a9bf83:
      to.x34_ = in.ReadReal32();
      break;
    case 0xea8b8272:
      to.x38_ = in.ReadBool();
      break;
    case 0x7ae7a309:
      to.x39_ = in.ReadBool();
      break;
    case 0x1a622474:
      to.x3a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrProjectileColorFadeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrProjectileColorFadeData::DeepCopyTo(const SLdrProjectileColorFadeData& from, SLdrProjectileColorFadeData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.x39_ = from.x39_;
  to.x3a_ = from.x3a_;
}

SLdrProjectileColorFadeData SLdrProjectileColorFadeData::MakeCopy(const SLdrProjectileColorFadeData& from) {
  SLdrProjectileColorFadeData copy;
  DeepCopyTo(from, copy);
  return copy;
}
