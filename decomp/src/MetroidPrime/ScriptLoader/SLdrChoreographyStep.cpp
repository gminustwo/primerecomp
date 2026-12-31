// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrChoreographyStep.hpp"

SLdrChoreographyStep::SLdrChoreographyStep()
: x0_(1)
, mChoreographyColor(ELdrChoreographyColor(0)) {}

SLdrChoreographyStep::~SLdrChoreographyStep() {}

void SLdrChoreographyStep::Load(SLdrChoreographyStep& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xad5f863b:
      to.x0_ = in.ReadInt32();
      break;
    case 0xa26d9852:
      to.mChoreographyColor = LdrToEnum_ChoreographyColor(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrChoreographyStep::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrChoreographyStep::DeepCopyTo(const SLdrChoreographyStep& from, SLdrChoreographyStep& to) {
  to.x0_ = from.x0_;
  to.mChoreographyColor = from.mChoreographyColor;
}

SLdrChoreographyStep SLdrChoreographyStep::MakeCopy(const SLdrChoreographyStep& from) {
  SLdrChoreographyStep copy;
  DeepCopyTo(from, copy);
  return copy;
}
