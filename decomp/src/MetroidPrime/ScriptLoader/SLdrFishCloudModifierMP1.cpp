// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrFishCloudModifierMP1.hpp"

SLdrFishCloudModifierMP1::SLdrFishCloudModifierMP1()
: mRadius(8.0f)
, mPriority(0.4f)
, mIsRepulsor(false)
, mSwirl(false) {}

SLdrFishCloudModifierMP1::~SLdrFishCloudModifierMP1() {}

void SLdrFishCloudModifierMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrFishCloudModifierMP1::Load(SLdrFishCloudModifierMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x67ec1ff2:
      to.mRadius = in.ReadReal32();
      break;
    case 0x11761ea3:
      to.mPriority = in.ReadReal32();
      break;
    case 0xf0bec849:
      to.mIsRepulsor = in.ReadBool();
      break;
    case 0x72df944a:
      to.mSwirl = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrFishCloudModifierMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrFishCloudModifierMP1::DeepCopyTo(const SLdrFishCloudModifierMP1& from, SLdrFishCloudModifierMP1& to) {
  to.mRadius = from.mRadius;
  to.mPriority = from.mPriority;
  to.mIsRepulsor = from.mIsRepulsor;
  to.mSwirl = from.mSwirl;
}

SLdrFishCloudModifierMP1 SLdrFishCloudModifierMP1::MakeCopy(const SLdrFishCloudModifierMP1& from) {
  SLdrFishCloudModifierMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrFishCloudModifierMP1);
