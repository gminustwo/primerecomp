// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrAnalogMovementCurves.hpp"

SLdrAnalogMovementCurves::SLdrAnalogMovementCurves() {}

SLdrAnalogMovementCurves::~SLdrAnalogMovementCurves() {}

void SLdrAnalogMovementCurves::Load(SLdrAnalogMovementCurves& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7e46c684:
      to.x0_.AssignFromStream(in, context.GetArena());
      break;
    case 0x73c696de:
      to.x38_.AssignFromStream(in, context.GetArena());
      break;
    case 0x5c97a8b2:
      to.x70_.AssignFromStream(in, context.GetArena());
      break;
    case 0xf9a18b91:
      to.xa8_.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrAnalogMovementCurves::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x7e46c684:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x73c696de:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0x5c97a8b2:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    case 0xf9a18b91:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrAnalogMovementCurves::DeepCopyTo(const SLdrAnalogMovementCurves& from, SLdrAnalogMovementCurves& to) {
  to.x0_ = from.x0_;
  to.x38_ = from.x38_;
  to.x70_ = from.x70_;
  to.xa8_ = from.xa8_;
}

SLdrAnalogMovementCurves SLdrAnalogMovementCurves::MakeCopy(const SLdrAnalogMovementCurves& from) {
  SLdrAnalogMovementCurves copy;
  DeepCopyTo(from, copy);
  return copy;
}
