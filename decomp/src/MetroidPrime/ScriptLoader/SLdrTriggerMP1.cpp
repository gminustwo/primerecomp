// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTriggerMP1.hpp"

SLdrTriggerMP1::SLdrTriggerMP1()
: x3c_(0.3f)
, mTriggerFlags(1)
, x44_(false)
, x45_(false)
, mDeactivateOnEntered(false)
, mDeactivateOnExited(false) {}

SLdrTriggerMP1::~SLdrTriggerMP1() {}

void SLdrTriggerMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTriggerMP1::Load(SLdrTriggerMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf00155e9:
      SLdrVector_MP1Typedef::Load(to.mForceField, in, context);
      break;
    case 0x3360e95e:
      SLdrContactDamage_MP1Typedef::Load(to.mContactDamage, in, context);
      break;
    case 0xf352815c:
      to.x3c_ = in.ReadReal32();
      break;
    case 0x7ad69562:
      to.mTriggerFlags = in.ReadInt32();
      break;
    case 0x860bf396:
      to.x44_ = in.ReadBool();
      break;
    case 0x0a2358d4:
      to.x45_ = in.ReadBool();
      break;
    case 0x9598280a:
      to.mDeactivateOnEntered = in.ReadBool();
      break;
    case 0x6b3ae137:
      to.mDeactivateOnExited = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTriggerMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xf00155e9:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0x3360e95e:
      size += SLdrContactDamage_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTriggerMP1::DeepCopyTo(const SLdrTriggerMP1& from, SLdrTriggerMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mForceField, to.mForceField);
  SLdrContactDamage_MP1Typedef::DeepCopyTo(from.mContactDamage, to.mContactDamage);
  to.x3c_ = from.x3c_;
  to.mTriggerFlags = from.mTriggerFlags;
  to.x44_ = from.x44_;
  to.x45_ = from.x45_;
  to.mDeactivateOnEntered = from.mDeactivateOnEntered;
  to.mDeactivateOnExited = from.mDeactivateOnExited;
}

SLdrTriggerMP1 SLdrTriggerMP1::MakeCopy(const SLdrTriggerMP1& from) {
  SLdrTriggerMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTriggerMP1);
