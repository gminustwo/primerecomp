// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrPathOffset.hpp"

SLdrPathOffset::SLdrPathOffset()
: mPathOffsetMethod(ELdrPathOffsetMethod(0))
, mUpdateInAir(true) {}

SLdrPathOffset::~SLdrPathOffset() {}

void SLdrPathOffset::Load(SLdrPathOffset& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd951f5ee:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xee178e0b:
      to.mPathOffsetMethod = LdrToEnum_PathOffsetMethod(in);
      break;
    case 0x20847098:
      to.mUpdateInAir = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrPathOffset::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xd951f5ee:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrPathOffset::DeepCopyTo(const SLdrPathOffset& from, SLdrPathOffset& to) {
  to.mSpline = from.mSpline;
  to.mPathOffsetMethod = from.mPathOffsetMethod;
  to.mUpdateInAir = from.mUpdateInAir;
}

SLdrPathOffset SLdrPathOffset::MakeCopy(const SLdrPathOffset& from) {
  SLdrPathOffset copy;
  DeepCopyTo(from, copy);
  return copy;
}
