// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCapsuleShapeData.hpp"

SLdrCapsuleShapeData::SLdrCapsuleShapeData()
: mCenter(CVector3f(0.0f, 0.0f, 0.0f))
, mRotation(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.5f)
, mLength(1.0f)
, mLocalOffset(true) {}

SLdrCapsuleShapeData::~SLdrCapsuleShapeData() {}

ETypedefInterfaceType SLdrCapsuleShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x32fa4c2d); }

void SLdrCapsuleShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCapsuleShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrCapsuleShapeData > copy = rstl::make_ncrc_ptr< SLdrCapsuleShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCapsuleShapeData::Load(SLdrCapsuleShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x77a7e5fb:
      to.mCenter = CVector3f(in);
      break;
    case 0x7b2a89d1:
      to.mRotation = CVector3f(in);
      break;
    case 0xfa599f99:
      to.mRadius = in.ReadReal32();
      break;
    case 0xadecdadb:
      to.mLength = in.ReadReal32();
      break;
    case 0x6906b188:
      to.mLocalOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCapsuleShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCapsuleShapeData::DeepCopyTo(const SLdrCapsuleShapeData& from, SLdrCapsuleShapeData& to) {
  to.mCenter = from.mCenter;
  to.mRotation = from.mRotation;
  to.mRadius = from.mRadius;
  to.mLength = from.mLength;
  to.mLocalOffset = from.mLocalOffset;
}

SLdrCapsuleShapeData SLdrCapsuleShapeData::MakeCopy(const SLdrCapsuleShapeData& from) {
  SLdrCapsuleShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCapsuleShapeData);
