// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrObjectTeleport.hpp"

SLdrObjectTeleport::SLdrObjectTeleport()
: x8_(CVector3f(0.0f, 0.0f, 0.0f))
, x14_(CVector3f(0.0f, 0.0f, 0.0f))
, mObjectFollowInitialOffsetSpace(ELdrObjectFollowInitialOffsetSpace(1))
, mObjectFollowOrientation(ELdrObjectFollowOrientation(0))
, x28_(false)
, x29_(false)
, x2a_(true) {}

SLdrObjectTeleport::~SLdrObjectTeleport() {}

void SLdrObjectTeleport::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrObjectTeleport::Load(SLdrObjectTeleport& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67662fed:
      to.x8_ = CVector3f(in);
      break;
    case 0x859473a4:
      to.x14_ = CVector3f(in);
      break;
    case 0xc95c3534:
      to.mObjectFollowInitialOffsetSpace = LdrToEnum_ObjectFollowInitialOffsetSpace(in);
      break;
    case 0xb9f27e22:
      to.mObjectFollowOrientation = LdrToEnum_ObjectFollowOrientation(in);
      break;
    case 0xeed5dc65:
      to.x28_ = in.ReadBool();
      break;
    case 0x23914122:
      to.x29_ = in.ReadBool();
      break;
    case 0x8c30aa90:
      to.x2a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrObjectTeleport::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrObjectTeleport::DeepCopyTo(const SLdrObjectTeleport& from, SLdrObjectTeleport& to) {
  to.x8_ = from.x8_;
  to.x14_ = from.x14_;
  to.mObjectFollowInitialOffsetSpace = from.mObjectFollowInitialOffsetSpace;
  to.mObjectFollowOrientation = from.mObjectFollowOrientation;
  to.x28_ = from.x28_;
  to.x29_ = from.x29_;
  to.x2a_ = from.x2a_;
}

SLdrObjectTeleport SLdrObjectTeleport::MakeCopy(const SLdrObjectTeleport& from) {
  SLdrObjectTeleport copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrObjectTeleport);
