// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAngularSpeed2_MP1Typedef.hpp"

SLdrAngularSpeed2_MP1Typedef::SLdrAngularSpeed2_MP1Typedef()
: mInput(0)
, mLowOut(0.0f)
, mHighOut(0.0f)
, mLowIn(1.0f)
, mHighIn(1.0f) {}

SLdrAngularSpeed2_MP1Typedef::~SLdrAngularSpeed2_MP1Typedef() {}

void SLdrAngularSpeed2_MP1Typedef::Load(SLdrAngularSpeed2_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46de1c38:
      SLdrInterpolateFlags_MP1Typedef::Load(to.mInterpolateFlags, in, context);
      break;
    case 0x6dc89096:
      to.mInput = in.ReadInt32();
      break;
    case 0x0cbca32b:
      to.mLowOut = in.ReadReal32();
      break;
    case 0x80b6950c:
      to.mHighOut = in.ReadReal32();
      break;
    case 0xc78ae097:
      to.mLowIn = in.ReadReal32();
      break;
    case 0x562cb54f:
      to.mHighIn = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAngularSpeed2_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x46de1c38:
      size += SLdrInterpolateFlags_MP1Typedef::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAngularSpeed2_MP1Typedef::DeepCopyTo(const SLdrAngularSpeed2_MP1Typedef& from, SLdrAngularSpeed2_MP1Typedef& to) {
  SLdrInterpolateFlags_MP1Typedef::DeepCopyTo(from.mInterpolateFlags, to.mInterpolateFlags);
  to.mInput = from.mInput;
  to.mLowOut = from.mLowOut;
  to.mHighOut = from.mHighOut;
  to.mLowIn = from.mLowIn;
  to.mHighIn = from.mHighIn;
}

SLdrAngularSpeed2_MP1Typedef SLdrAngularSpeed2_MP1Typedef::MakeCopy(const SLdrAngularSpeed2_MP1Typedef& from) {
  SLdrAngularSpeed2_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
