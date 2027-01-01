// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSecondaryEffect_MP1Typedef.hpp"

SLdrSecondaryEffect_MP1Typedef::SLdrSecondaryEffect_MP1Typedef()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid())
, x30_(CObjectId::Invalid())
, x40_(CObjectId::Invalid())
, x50_(CObjectId::Invalid())
, x60_(CObjectId::Invalid())
, x70_(CObjectId::Invalid())
, x80_(true) {}

SLdrSecondaryEffect_MP1Typedef::~SLdrSecondaryEffect_MP1Typedef() {}

void SLdrSecondaryEffect_MP1Typedef::Load(SLdrSecondaryEffect_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3cf9af78:
      to.x0_ = CObjectId(in);
      break;
    case 0x49578794:
      to.x10_ = CObjectId(in);
      break;
    case 0xeabe5abc:
      to.x20_ = CObjectId(in);
      break;
    case 0xf4d3d594:
      to.x30_ = CObjectId(in);
      break;
    case 0x0f6aeae4:
      to.x40_ = CObjectId(in);
      break;
    case 0x243111af:
      to.x50_ = CObjectId(in);
      break;
    case 0xc477c0c3:
      to.x60_ = CObjectId(in);
      break;
    case 0x27ef0ba6:
      to.x70_ = CObjectId(in);
      break;
    case 0x4c5e139a:
      to.x80_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSecondaryEffect_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSecondaryEffect_MP1Typedef::DeepCopyTo(const SLdrSecondaryEffect_MP1Typedef& from, SLdrSecondaryEffect_MP1Typedef& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
  to.x30_ = from.x30_;
  to.x40_ = from.x40_;
  to.x50_ = from.x50_;
  to.x60_ = from.x60_;
  to.x70_ = from.x70_;
  to.x80_ = from.x80_;
}

SLdrSecondaryEffect_MP1Typedef SLdrSecondaryEffect_MP1Typedef::MakeCopy(const SLdrSecondaryEffect_MP1Typedef& from) {
  SLdrSecondaryEffect_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
