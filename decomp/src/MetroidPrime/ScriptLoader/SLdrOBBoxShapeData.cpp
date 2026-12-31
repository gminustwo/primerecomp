// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOBBoxShapeData.hpp"

SLdrOBBoxShapeData::SLdrOBBoxShapeData()
: mCenter(CVector3f(0.0f, 0.0f, 0.0f))
, mRotation(CVector3f(0.0f, 0.0f, 0.0f))
, mSize(CVector3f(1.0f, 1.0f, 1.0f))
, mLocalOffset(true) {}

SLdrOBBoxShapeData::~SLdrOBBoxShapeData() {}

ETypedefInterfaceType SLdrOBBoxShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xcef3fcf1); }

void SLdrOBBoxShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrOBBoxShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrOBBoxShapeData > copy = rstl::make_ncrc_ptr< SLdrOBBoxShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrOBBoxShapeData::Load(SLdrOBBoxShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7199772e:
      to.mCenter = CVector3f(in);
      break;
    case 0x2a65c84b:
      to.mRotation = CVector3f(in);
      break;
    case 0xd4fe58a9:
      to.mSize = CVector3f(in);
      break;
    case 0x911c7a59:
      to.mLocalOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOBBoxShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOBBoxShapeData::DeepCopyTo(const SLdrOBBoxShapeData& from, SLdrOBBoxShapeData& to) {
  to.mCenter = from.mCenter;
  to.mRotation = from.mRotation;
  to.mSize = from.mSize;
  to.mLocalOffset = from.mLocalOffset;
}

SLdrOBBoxShapeData SLdrOBBoxShapeData::MakeCopy(const SLdrOBBoxShapeData& from) {
  SLdrOBBoxShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrOBBoxShapeData);
