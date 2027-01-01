// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCappedCylinderShapeData.hpp"

SLdrCappedCylinderShapeData::SLdrCappedCylinderShapeData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRotation(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.5f)
, mLength(1.0f)
, mLocalOffset(true) {}

SLdrCappedCylinderShapeData::~SLdrCappedCylinderShapeData() {}

ETypedefInterfaceType SLdrCappedCylinderShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x06c7e0ae); }

void SLdrCappedCylinderShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCappedCylinderShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrCappedCylinderShapeData > copy = rstl::make_ncrc_ptr< SLdrCappedCylinderShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCappedCylinderShapeData::Load(SLdrCappedCylinderShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x4a515a01:
      to.mOffset = CVector3f(in);
      break;
    case 0x25d57772:
      to.mRotation = CVector3f(in);
      break;
    case 0x042a3629:
      to.mRadius = in.ReadReal32();
      break;
    case 0x5abbfd19:
      to.mLength = in.ReadReal32();
      break;
    case 0xa42b45c5:
      to.mLocalOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCappedCylinderShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCappedCylinderShapeData::DeepCopyTo(const SLdrCappedCylinderShapeData& from, SLdrCappedCylinderShapeData& to) {
  to.mOffset = from.mOffset;
  to.mRotation = from.mRotation;
  to.mRadius = from.mRadius;
  to.mLength = from.mLength;
  to.mLocalOffset = from.mLocalOffset;
}

SLdrCappedCylinderShapeData SLdrCappedCylinderShapeData::MakeCopy(const SLdrCappedCylinderShapeData& from) {
  SLdrCappedCylinderShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCappedCylinderShapeData);
