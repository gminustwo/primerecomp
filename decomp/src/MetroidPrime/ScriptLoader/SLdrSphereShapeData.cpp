// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSphereShapeData.hpp"

SLdrSphereShapeData::SLdrSphereShapeData()
: mCenter(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.5f)
, mLocalOffset(true) {}

SLdrSphereShapeData::~SLdrSphereShapeData() {}

ETypedefInterfaceType SLdrSphereShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x6ede23e6); }

void SLdrSphereShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrSphereShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrSphereShapeData > copy = rstl::make_ncrc_ptr< SLdrSphereShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrSphereShapeData::Load(SLdrSphereShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x1d62d49d:
      to.mCenter = CVector3f(in);
      break;
    case 0x9988156a:
      to.mRadius = in.ReadReal32();
      break;
    case 0x8bf22d17:
      to.mLocalOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSphereShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSphereShapeData::DeepCopyTo(const SLdrSphereShapeData& from, SLdrSphereShapeData& to) {
  to.mCenter = from.mCenter;
  to.mRadius = from.mRadius;
  to.mLocalOffset = from.mLocalOffset;
}

SLdrSphereShapeData SLdrSphereShapeData::MakeCopy(const SLdrSphereShapeData& from) {
  SLdrSphereShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrSphereShapeData);
