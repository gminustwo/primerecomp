// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAcousticBounds.hpp"

SLdrAcousticBounds::SLdrAcousticBounds()
: x0_(CVector3f(0.0f, 0.0f, 0.0f))
, mAcousticBoundsType(ELdrAcousticBoundsType(0)) {}

SLdrAcousticBounds::~SLdrAcousticBounds() {}

void SLdrAcousticBounds::Load(SLdrAcousticBounds& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b030735:
      to.x0_ = CVector3f(in);
      break;
    case 0x18b98b84:
      to.mAcousticBoundsType = LdrToEnum_AcousticBoundsType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAcousticBounds::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAcousticBounds::DeepCopyTo(const SLdrAcousticBounds& from, SLdrAcousticBounds& to) {
  to.x0_ = from.x0_;
  to.mAcousticBoundsType = from.mAcousticBoundsType;
}

SLdrAcousticBounds SLdrAcousticBounds::MakeCopy(const SLdrAcousticBounds& from) {
  SLdrAcousticBounds copy;
  DeepCopyTo(from, copy);
  return copy;
}
