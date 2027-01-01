// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrSilhouetteShellMaterialLooseData.hpp"

SLdrSilhouetteShellMaterialLooseData::SLdrSilhouetteShellMaterialLooseData()
: x0_(CObjectId::Invalid())
, x10_(CObjectId::Invalid())
, x20_(CObjectId::Invalid()) {}

SLdrSilhouetteShellMaterialLooseData::~SLdrSilhouetteShellMaterialLooseData() {}

void SLdrSilhouetteShellMaterialLooseData::Load(SLdrSilhouetteShellMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xe957983e:
      to.x0_ = CObjectId(in);
      break;
    case 0x1483a346:
      to.x10_ = CObjectId(in);
      break;
    case 0xe1b2a688:
      to.x20_ = CObjectId(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrSilhouetteShellMaterialLooseData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrSilhouetteShellMaterialLooseData::DeepCopyTo(const SLdrSilhouetteShellMaterialLooseData& from, SLdrSilhouetteShellMaterialLooseData& to) {
  to.x0_ = from.x0_;
  to.x10_ = from.x10_;
  to.x20_ = from.x20_;
}

SLdrSilhouetteShellMaterialLooseData SLdrSilhouetteShellMaterialLooseData::MakeCopy(const SLdrSilhouetteShellMaterialLooseData& from) {
  SLdrSilhouetteShellMaterialLooseData copy;
  DeepCopyTo(from, copy);
  return copy;
}
