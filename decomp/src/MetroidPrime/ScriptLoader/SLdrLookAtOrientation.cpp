// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrLookAtOrientation.hpp"

SLdrLookAtOrientation::SLdrLookAtOrientation()
: mLookAtType(ELdrLookAtType(0)) {}

SLdrLookAtOrientation::~SLdrLookAtOrientation() {}

void SLdrLookAtOrientation::Load(SLdrLookAtOrientation& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x49279612:
      to.mLookAtType = LdrToEnum_LookAtType(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrLookAtOrientation::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrLookAtOrientation::DeepCopyTo(const SLdrLookAtOrientation& from, SLdrLookAtOrientation& to) {
  to.mLookAtType = from.mLookAtType;
}

SLdrLookAtOrientation SLdrLookAtOrientation::MakeCopy(const SLdrLookAtOrientation& from) {
  SLdrLookAtOrientation copy;
  DeepCopyTo(from, copy);
  return copy;
}
