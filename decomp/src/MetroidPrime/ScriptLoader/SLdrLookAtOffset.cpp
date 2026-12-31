// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLookAtOffset.hpp"

SLdrLookAtOffset::SLdrLookAtOffset() {}

SLdrLookAtOffset::~SLdrLookAtOffset() {}

void SLdrLookAtOffset::Load(SLdrLookAtOffset& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8cd159f5:
      to.mSideSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x7e6eb0b3:
      to.mForwardSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0x3f1db264:
      to.mUpSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLookAtOffset::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x8cd159f5:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x7e6eb0b3:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x3f1db264:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrLookAtOffset::DeepCopyTo(const SLdrLookAtOffset& from, SLdrLookAtOffset& to) {
  to.mSideSpline = from.mSideSpline;
  to.mForwardSpline = from.mForwardSpline;
  to.mUpSpline = from.mUpSpline;
}

SLdrLookAtOffset SLdrLookAtOffset::MakeCopy(const SLdrLookAtOffset& from) {
  SLdrLookAtOffset copy;
  DeepCopyTo(from, copy);
  return copy;
}
