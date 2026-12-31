// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPointShapeData.hpp"

SLdrPointShapeData::SLdrPointShapeData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, x14_(1.0f) {}

SLdrPointShapeData::~SLdrPointShapeData() {}

ETypedefInterfaceType SLdrPointShapeData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xf80976bd); }

void SLdrPointShapeData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrPointShapeData::Clone() const {
  rstl::ncrc_ptr< SLdrPointShapeData > copy = rstl::make_ncrc_ptr< SLdrPointShapeData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrPointShapeData::Load(SLdrPointShapeData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x48d567c4:
      to.mOffset = CVector3f(in);
      break;
    case 0xbde35fd8:
      to.x14_ = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPointShapeData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrPointShapeData::DeepCopyTo(const SLdrPointShapeData& from, SLdrPointShapeData& to) {
  to.mOffset = from.mOffset;
  to.x14_ = from.x14_;
}

SLdrPointShapeData SLdrPointShapeData::MakeCopy(const SLdrPointShapeData& from) {
  SLdrPointShapeData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrPointShapeData);
