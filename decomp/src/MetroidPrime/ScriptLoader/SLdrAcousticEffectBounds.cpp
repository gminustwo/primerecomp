// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAcousticEffectBounds.hpp"

SLdrAcousticEffectBounds::SLdrAcousticEffectBounds()
: x0_(CVector3f(0.0f, 0.0f, 0.0f))
, mAcousticEffectBoundsType(ELdrAcousticEffectBoundsType(0))
, x3c_(false)
, x3d_(false)
, x3e_(false) {}

SLdrAcousticEffectBounds::~SLdrAcousticEffectBounds() {}

void SLdrAcousticEffectBounds::Load(SLdrAcousticEffectBounds& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x083be724:
      to.x0_ = CVector3f(in);
      break;
    case 0x4a83dc31:
      NScriptLoader::LoadTypedefs(to.x10_, in, context);
      break;
    case 0x5d0fe932:
      to.mAcousticEffectBoundsType = LdrToEnum_AcousticEffectBoundsType(in);
      break;
    case 0x48b4d60f:
      to.x3c_ = in.ReadBool();
      break;
    case 0xad5043ec:
      to.x3d_ = in.ReadBool();
      break;
    case 0x3dc528d2:
      to.x3e_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAcousticEffectBounds::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4a83dc31:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAcousticEffectBounds::DeepCopyTo(const SLdrAcousticEffectBounds& from, SLdrAcousticEffectBounds& to) {
  to.x0_ = from.x0_;
  NScriptLoader::DeepCopy(from.x10_, to.x10_);
  to.mAcousticEffectBoundsType = from.mAcousticEffectBoundsType;
  to.x3c_ = from.x3c_;
  to.x3d_ = from.x3d_;
  to.x3e_ = from.x3e_;
}

SLdrAcousticEffectBounds SLdrAcousticEffectBounds::MakeCopy(const SLdrAcousticEffectBounds& from) {
  SLdrAcousticEffectBounds copy;
  DeepCopyTo(from, copy);
  return copy;
}
