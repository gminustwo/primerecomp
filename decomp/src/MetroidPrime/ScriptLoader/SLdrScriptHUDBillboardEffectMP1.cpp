// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrScriptHUDBillboardEffectMP1.hpp"

SLdrScriptHUDBillboardEffectMP1::SLdrScriptHUDBillboardEffectMP1()
: x8_(CObjectId::Invalid())
, x18_(CObjectId::Invalid())
, x28_(CColor4f(1.0f, 1.0f, 1.0f, 1.0f))
, mHUDBillboardEffectTypeMP1(ELdrHUDBillboardEffectTypeMP1(0))
, x3c_(1)
, x40_(0)
, x44_(0)
, x48_(false)
, x49_(false)
, x4a_(true) {}

SLdrScriptHUDBillboardEffectMP1::~SLdrScriptHUDBillboardEffectMP1() {}

void SLdrScriptHUDBillboardEffectMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrScriptHUDBillboardEffectMP1::Load(SLdrScriptHUDBillboardEffectMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x98582183:
      to.x8_ = CObjectId(in);
      break;
    case 0x30d35e90:
      to.x18_ = CObjectId(in);
      break;
    case 0xaa87796b:
      to.x28_ = CColor4f(in);
      break;
    case 0xe00a5ee9:
      to.mHUDBillboardEffectTypeMP1 = LdrToEnum_HUDBillboardEffectTypeMP1(in);
      break;
    case 0x42f6b51e:
      to.x3c_ = in.ReadInt32();
      break;
    case 0xf53754d0:
      to.x40_ = in.ReadUint32();
      break;
    case 0x08916fff:
      to.x44_ = in.ReadUint32();
      break;
    case 0x72ebee40:
      to.x48_ = in.ReadBool();
      break;
    case 0x39dbcbfd:
      to.x49_ = in.ReadBool();
      break;
    case 0x369df4fa:
      to.x4a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrScriptHUDBillboardEffectMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrScriptHUDBillboardEffectMP1::DeepCopyTo(const SLdrScriptHUDBillboardEffectMP1& from, SLdrScriptHUDBillboardEffectMP1& to) {
  to.x8_ = from.x8_;
  to.x18_ = from.x18_;
  to.x28_ = from.x28_;
  to.mHUDBillboardEffectTypeMP1 = from.mHUDBillboardEffectTypeMP1;
  to.x3c_ = from.x3c_;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
}

SLdrScriptHUDBillboardEffectMP1 SLdrScriptHUDBillboardEffectMP1::MakeCopy(const SLdrScriptHUDBillboardEffectMP1& from) {
  SLdrScriptHUDBillboardEffectMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrScriptHUDBillboardEffectMP1);
