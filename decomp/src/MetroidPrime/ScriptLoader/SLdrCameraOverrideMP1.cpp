// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrCameraOverrideMP1.hpp"

SLdrCameraOverrideMP1::SLdrCameraOverrideMP1()
: mNearClipDistance(0.0f)
, mFarClipDistance(0.0f) {}

SLdrCameraOverrideMP1::~SLdrCameraOverrideMP1() {}

void SLdrCameraOverrideMP1::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrCameraOverrideMP1::Load(SLdrCameraOverrideMP1& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x0627510f:
      to.mNearClipDistance = in.ReadReal32();
      break;
    case 0x79f3b0ca:
      to.mFarClipDistance = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrCameraOverrideMP1::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrCameraOverrideMP1::DeepCopyTo(const SLdrCameraOverrideMP1& from, SLdrCameraOverrideMP1& to) {
  to.mNearClipDistance = from.mNearClipDistance;
  to.mFarClipDistance = from.mFarClipDistance;
}

SLdrCameraOverrideMP1 SLdrCameraOverrideMP1::MakeCopy(const SLdrCameraOverrideMP1& from) {
  SLdrCameraOverrideMP1 copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrCameraOverrideMP1);
