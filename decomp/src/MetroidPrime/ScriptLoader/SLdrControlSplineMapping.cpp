// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlSplineMapping.hpp"

SLdrControlSplineMapping::SLdrControlSplineMapping()
: mControlSpline(ELdrControlSpline(0)) {}

SLdrControlSplineMapping::~SLdrControlSplineMapping() {}

void SLdrControlSplineMapping::Load(SLdrControlSplineMapping& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x35039569:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    case 0xa61e1058:
      to.mControlSpline = LdrToEnum_ControlSpline(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlSplineMapping::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x35039569:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlSplineMapping::DeepCopyTo(const SLdrControlSplineMapping& from, SLdrControlSplineMapping& to) {
  to.mSpline = from.mSpline;
  to.mControlSpline = from.mControlSpline;
}

SLdrControlSplineMapping SLdrControlSplineMapping::MakeCopy(const SLdrControlSplineMapping& from) {
  SLdrControlSplineMapping copy;
  DeepCopyTo(from, copy);
  return copy;
}
