// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCollisionBehaviorData.hpp"

SLdrCollisionBehaviorData::SLdrCollisionBehaviorData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.2f)
, mLookAtType(ELdrLookAtType(0))
, x1c_(false) {}

SLdrCollisionBehaviorData::~SLdrCollisionBehaviorData() {}

ETypedefInterfaceType SLdrCollisionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x3a66469e); }

void SLdrCollisionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrCollisionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrCollisionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrCollisionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrCollisionBehaviorData::Load(SLdrCollisionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe9afd90f:
      to.mOffset = CVector3f(in);
      break;
    case 0x78887ab3:
      to.mRadius = in.ReadReal32();
      break;
    case 0xb93856aa:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    case 0x7f60a3b0:
      to.x1c_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCollisionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCollisionBehaviorData::DeepCopyTo(const SLdrCollisionBehaviorData& from, SLdrCollisionBehaviorData& to) {
  to.mOffset = from.mOffset;
  to.mRadius = from.mRadius;
  to.mLookAtType = from.mLookAtType;
  to.x1c_ = from.x1c_;
}

SLdrCollisionBehaviorData SLdrCollisionBehaviorData::MakeCopy(const SLdrCollisionBehaviorData& from) {
  SLdrCollisionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrCollisionBehaviorData);
