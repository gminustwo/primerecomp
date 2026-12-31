// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFlickerBatMP1.hpp"

SLdrFlickerBatMP1::SLdrFlickerBatMP1()
: mFlavor(0)
, x304_(true)
, mStartsVisible(false)
, mEnableLineOfSight(true) {}

SLdrFlickerBatMP1::~SLdrFlickerBatMP1() {}

void SLdrFlickerBatMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFlickerBatMP1::Load(SLdrFlickerBatMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfaf12427:
      SLdrPatterned_MP1Typedef::Load(to.mPatterned, in, context);
      break;
    case 0xb9b4b262:
      SLdrActorInformation_MP1Typedef::Load(to.mActorInformation, in, context);
      break;
    case 0xd169d8d8:
      to.mFlavor = in.ReadInt32();
      break;
    case 0x73e90a07:
      to.x304_ = in.ReadBool();
      break;
    case 0xb570220c:
      to.mStartsVisible = in.ReadBool();
      break;
    case 0x87911375:
      to.mEnableLineOfSight = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFlickerBatMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xfaf12427:
      size += SLdrPatterned_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    case 0xb9b4b262:
      size += SLdrActorInformation_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrFlickerBatMP1::DeepCopyTo(const SLdrFlickerBatMP1& from, SLdrFlickerBatMP1& to) {
  SLdrPatterned_MP1Typedef::DeepCopyTo(from.mPatterned, to.mPatterned);
  SLdrActorInformation_MP1Typedef::DeepCopyTo(from.mActorInformation, to.mActorInformation);
  to.mFlavor = from.mFlavor;
  to.x304_ = from.x304_;
  to.mStartsVisible = from.mStartsVisible;
  to.mEnableLineOfSight = from.mEnableLineOfSight;
}

SLdrFlickerBatMP1 SLdrFlickerBatMP1::MakeCopy(const SLdrFlickerBatMP1& from) {
  SLdrFlickerBatMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFlickerBatMP1);
