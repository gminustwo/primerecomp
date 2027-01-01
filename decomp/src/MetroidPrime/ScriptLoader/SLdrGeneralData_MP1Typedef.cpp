// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrGeneralData_MP1Typedef.hpp"

SLdrGeneralData_MP1Typedef::SLdrGeneralData_MP1Typedef()
: mDuration(1.0f)
, mSfxDist(1e+01f) {}

SLdrGeneralData_MP1Typedef::~SLdrGeneralData_MP1Typedef() {}

void SLdrGeneralData_MP1Typedef::Load(SLdrGeneralData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x2b6055a2:
      to.mDuration = in.ReadReal32();
      break;
    case 0x3d0c4cae:
      to.mSfxDist = in.ReadReal32();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrGeneralData_MP1Typedef::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrGeneralData_MP1Typedef::DeepCopyTo(const SLdrGeneralData_MP1Typedef& from, SLdrGeneralData_MP1Typedef& to) {
  to.mDuration = from.mDuration;
  to.mSfxDist = from.mSfxDist;
}

SLdrGeneralData_MP1Typedef SLdrGeneralData_MP1Typedef::MakeCopy(const SLdrGeneralData_MP1Typedef& from) {
  SLdrGeneralData_MP1Typedef copy;
  DeepCopyTo(from, copy);
  return copy;
}
