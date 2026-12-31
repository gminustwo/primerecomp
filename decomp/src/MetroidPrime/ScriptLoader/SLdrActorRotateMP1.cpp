// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrActorRotateMP1.hpp"

SLdrActorRotateMP1::SLdrActorRotateMP1()
: mMaxTime(0.0f)
, mUpdateOnCreation(false)
, mUpdateActors(false)
, x1a_(false) {}

SLdrActorRotateMP1::~SLdrActorRotateMP1() {}

void SLdrActorRotateMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrActorRotateMP1::Load(SLdrActorRotateMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3f1504bf:
      SLdrVector_MP1Typedef::Load(to.mRotation, in, context);
      break;
    case 0x5e343ba7:
      to.mMaxTime = in.ReadReal32();
      break;
    case 0x27d71f0d:
      to.mUpdateOnCreation = in.ReadBool();
      break;
    case 0x5bd2710c:
      to.mUpdateActors = in.ReadBool();
      break;
    case 0x41368dc6:
      to.x1a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrActorRotateMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x3f1504bf:
      size += SLdrVector_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrActorRotateMP1::DeepCopyTo(const SLdrActorRotateMP1& from, SLdrActorRotateMP1& to) {
  SLdrVector_MP1Typedef::DeepCopyTo(from.mRotation, to.mRotation);
  to.mMaxTime = from.mMaxTime;
  to.mUpdateOnCreation = from.mUpdateOnCreation;
  to.mUpdateActors = from.mUpdateActors;
  to.x1a_ = from.x1a_;
}

SLdrActorRotateMP1 SLdrActorRotateMP1::MakeCopy(const SLdrActorRotateMP1& from) {
  SLdrActorRotateMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrActorRotateMP1);
