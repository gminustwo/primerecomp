// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrControlCommandSpoof.hpp"

SLdrControlCommandSpoof::SLdrControlCommandSpoof()
: x0_(CDataEnumValue::Invalid()) {}

SLdrControlCommandSpoof::~SLdrControlCommandSpoof() {}

void SLdrControlCommandSpoof::Load(SLdrControlCommandSpoof& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xcd372e76:
      to.x0_ = CDataEnumValue(in);
      break;
    case 0x833be30f:
      to.mSpline.AssignFromStream(in, context.GetArena());
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrControlCommandSpoof::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x833be30f:
      size += CMayaSpline::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrControlCommandSpoof::DeepCopyTo(const SLdrControlCommandSpoof& from, SLdrControlCommandSpoof& to) {
  to.x0_ = from.x0_;
  to.mSpline = from.mSpline;
}

SLdrControlCommandSpoof SLdrControlCommandSpoof::MakeCopy(const SLdrControlCommandSpoof& from) {
  SLdrControlCommandSpoof copy;
  DeepCopyTo(from, copy);
  return copy;
}
