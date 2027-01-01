// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAABoxShapeData.hpp"

SLdrAABoxShapeData::SLdrAABoxShapeData()
: mCenter(CVector3f(0.0f, 0.0f, 0.0f))
, mSize(CVector3f(1.0f, 1.0f, 1.0f))
, mLocalOffset(true) {}

SLdrAABoxShapeData::~SLdrAABoxShapeData() {}

ETypedefInterfaceType SLdrAABoxShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x80da4f71); }

void SLdrAABoxShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrAABoxShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrAABoxShapeData > copy = rstl::make_ncrc_ptr< SLdrAABoxShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrAABoxShapeData::Load(SLdrAABoxShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xa268a4f4:
      to.mCenter = CVector3f(in);
      break;
    case 0xa8692fa4:
      to.mSize = CVector3f(in);
      break;
    case 0x6c0a4979:
      to.mLocalOffset = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAABoxShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrAABoxShapeData::DeepCopyTo(const SLdrAABoxShapeData& from, SLdrAABoxShapeData& to) {
  to.mCenter = from.mCenter;
  to.mSize = from.mSize;
  to.mLocalOffset = from.mLocalOffset;
}

SLdrAABoxShapeData SLdrAABoxShapeData::MakeCopy(const SLdrAABoxShapeData& from) {
  SLdrAABoxShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrAABoxShapeData);
