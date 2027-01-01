// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTerrainAlignmentData.hpp"

SLdrTerrainAlignmentData::SLdrTerrainAlignmentData()
: x0_(0.5f)
, x4_(0.5f)
, x8_(3.6e+02f)
, xc_(0.1f)
, x10_(1.0f)
, x14_(true) {}

SLdrTerrainAlignmentData::~SLdrTerrainAlignmentData() {}

void SLdrTerrainAlignmentData::Load(SLdrTerrainAlignmentData& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x5e3e4ee0:
      to.x0_ = in.ReadReal32();
      break;
    case 0xd324c1a8:
      to.x4_ = in.ReadReal32();
      break;
    case 0xe7941e35:
      to.x8_ = in.ReadReal32();
      break;
    case 0x25868f84:
      to.xc_ = in.ReadReal32();
      break;
    case 0x27c8a3cc:
      to.x10_ = in.ReadReal32();
      break;
    case 0xc9326e95:
      to.x14_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTerrainAlignmentData::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    in.SkipAhead(bytes);
  }
  return size;
}

void SLdrTerrainAlignmentData::DeepCopyTo(const SLdrTerrainAlignmentData& from, SLdrTerrainAlignmentData& to) {
  to.x0_ = from.x0_;
  to.x4_ = from.x4_;
  to.x8_ = from.x8_;
  to.xc_ = from.xc_;
  to.x10_ = from.x10_;
  to.x14_ = from.x14_;
}

SLdrTerrainAlignmentData SLdrTerrainAlignmentData::MakeCopy(const SLdrTerrainAlignmentData& from) {
  SLdrTerrainAlignmentData copy;
  DeepCopyTo(from, copy);
  return copy;
}
