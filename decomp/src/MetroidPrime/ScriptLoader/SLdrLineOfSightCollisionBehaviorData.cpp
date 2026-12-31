// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLineOfSightCollisionBehaviorData.hpp"

SLdrLineOfSightCollisionBehaviorData::SLdrLineOfSightCollisionBehaviorData()
: mOffset(CVector3f(0.0f, 0.0f, 0.0f))
, mRadius(0.0f)
, mDelay(0.0f)
, mLookAtType(ELdrLookAtType(0))
, x20_(false) {}

SLdrLineOfSightCollisionBehaviorData::~SLdrLineOfSightCollisionBehaviorData() {}

ETypedefInterfaceType SLdrLineOfSightCollisionBehaviorData::GetTypedefInterfaceType() const { return ETypedefInterfaceType(0x30808930); }

void SLdrLineOfSightCollisionBehaviorData::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

rstl::ncrc_ptr< STypedefInterfaceProperties > SLdrLineOfSightCollisionBehaviorData::Clone() const {
  rstl::ncrc_ptr< SLdrLineOfSightCollisionBehaviorData > copy = rstl::make_ncrc_ptr< SLdrLineOfSightCollisionBehaviorData >();
  DeepCopyTo(*this, *copy);
  return copy;
}

void SLdrLineOfSightCollisionBehaviorData::Load(SLdrLineOfSightCollisionBehaviorData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x9ad80886:
      to.mOffset = CVector3f(in);
      break;
    case 0x01b0f88e:
      to.mRadius = in.ReadReal32();
      break;
    case 0xb778f26a:
      to.mDelay = in.ReadReal32();
      break;
    case 0x75a1def0:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    case 0xf02af50d:
      to.x20_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLineOfSightCollisionBehaviorData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLineOfSightCollisionBehaviorData::DeepCopyTo(const SLdrLineOfSightCollisionBehaviorData& from, SLdrLineOfSightCollisionBehaviorData& to) {
  to.mOffset = from.mOffset;
  to.mRadius = from.mRadius;
  to.mDelay = from.mDelay;
  to.mLookAtType = from.mLookAtType;
  to.x20_ = from.x20_;
}

SLdrLineOfSightCollisionBehaviorData SLdrLineOfSightCollisionBehaviorData::MakeCopy(const SLdrLineOfSightCollisionBehaviorData& from) {
  SLdrLineOfSightCollisionBehaviorData copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_TYPEDEF(SLdrLineOfSightCollisionBehaviorData);
