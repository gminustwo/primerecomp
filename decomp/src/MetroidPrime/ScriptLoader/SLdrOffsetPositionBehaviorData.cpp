// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrOffsetPositionBehaviorData.hpp"

SLdrOffsetPositionBehaviorData::SLdrOffsetPositionBehaviorData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mPositionOffsetType(ELdrPositionOffsetType(0)) {}

SLdrOffsetPositionBehaviorData::~SLdrOffsetPositionBehaviorData() {}

ETypedefInterfaceType SLdrOffsetPositionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0xb5f34bd6); }

void SLdrOffsetPositionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrOffsetPositionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrOffsetPositionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrOffsetPositionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrOffsetPositionBehaviorData::Load(SLdrOffsetPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x147a053e:
      to.mOffset = CVector3f(in);
      break;
    case 0x53c6b0fc:
      to.mPositionOffsetType = LdrToEnum_PositionOffsetType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrOffsetPositionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrOffsetPositionBehaviorData::DeepCopyTo(const SLdrOffsetPositionBehaviorData& from, SLdrOffsetPositionBehaviorData& to) {
  to.mOffset = from.mOffset;
  to.mPositionOffsetType = from.mPositionOffsetType;
}

SLdrOffsetPositionBehaviorData SLdrOffsetPositionBehaviorData::MakeCopy(const SLdrOffsetPositionBehaviorData& from) {
  SLdrOffsetPositionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrOffsetPositionBehaviorData);
