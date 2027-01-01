// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAABoxMagnet.hpp"

SLdrAABoxMagnet::SLdrAABoxMagnet()
: mAABoxFace(ELdrAABoxFace(0))
, xc_(false) {}

SLdrAABoxMagnet::~SLdrAABoxMagnet() {}

void SLdrAABoxMagnet::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrAABoxMagnet::Load(SLdrAABoxMagnet& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0c85a387:
      to.mAABoxFace = LdrToEnum_AABoxFace(in);
      break;
    case 0x92f70e49:
      to.xc_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAABoxMagnet::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAABoxMagnet::DeepCopyTo(const SLdrAABoxMagnet& from, SLdrAABoxMagnet& to) {
  to.mAABoxFace = from.mAABoxFace;
  to.xc_ = from.xc_;
}

SLdrAABoxMagnet SLdrAABoxMagnet::MakeCopy(const SLdrAABoxMagnet& from) {
  SLdrAABoxMagnet copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrAABoxMagnet);
