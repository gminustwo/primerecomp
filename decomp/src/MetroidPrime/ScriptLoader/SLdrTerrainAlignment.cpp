// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrTerrainAlignment.hpp"

SLdrTerrainAlignment::SLdrTerrainAlignment()
: x34_(0.75f)
, x38_(0)
, mTerrainAlignmentSurfaceType(ELdrTerrainAlignmentSurfaceType(0))
, mTerrainAlignmentRotationTarget(ELdrTerrainAlignmentRotationTarget(0))
, x44_(2.0f)
, x48_(6e+01f)
, x4c_(9.0f)
, x50_(7.2e+02f)
, x54_(true)
, x55_(true)
, x56_(false)
, x57_(false)
, x58_(true) {}

SLdrTerrainAlignment::~SLdrTerrainAlignment() {}

void SLdrTerrainAlignment::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrTerrainAlignment::Load(SLdrTerrainAlignment& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xced755d9:
      SLdrCollisionFilters::Load(to.x8_, in, context);
      break;
    case 0x1107c3a2:
      SLdrCollisionFilters::Load(to.x1e_, in, context);
      break;
    case 0x70b01e4e:
      to.x34_ = in.ReadReal32();
      break;
    case 0x09350cec:
      to.x38_ = in.ReadUint32();
      break;
    case 0x827faae5:
      to.mTerrainAlignmentSurfaceType = LdrToEnum_TerrainAlignmentSurfaceType(in);
      break;
    case 0xe485c65b:
      to.mTerrainAlignmentRotationTarget = LdrToEnum_TerrainAlignmentRotationTarget(in);
      break;
    case 0x0e2ca458:
      to.x44_ = in.ReadReal32();
      break;
    case 0x65839a91:
      to.x48_ = in.ReadReal32();
      break;
    case 0xb138a3d4:
      to.x4c_ = in.ReadReal32();
      break;
    case 0x88e0c806:
      to.x50_ = in.ReadReal32();
      break;
    case 0xcffe5275:
      to.x54_ = in.ReadBool();
      break;
    case 0xacaf66dd:
      to.x55_ = in.ReadBool();
      break;
    case 0x7057694d:
      to.x56_ = in.ReadBool();
      break;
    case 0xc03e8557:
      to.x57_ = in.ReadBool();
      break;
    case 0x73caf097:
      to.x58_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrTerrainAlignment::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xced755d9:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    case 0x1107c3a2:
      size += SLdrCollisionFilters::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrTerrainAlignment::DeepCopyTo(const SLdrTerrainAlignment& from, SLdrTerrainAlignment& to) {
  SLdrCollisionFilters::DeepCopyTo(from.x8_, to.x8_);
  SLdrCollisionFilters::DeepCopyTo(from.x1e_, to.x1e_);
  to.x34_ = from.x34_;
  to.x38_ = from.x38_;
  to.mTerrainAlignmentSurfaceType = from.mTerrainAlignmentSurfaceType;
  to.mTerrainAlignmentRotationTarget = from.mTerrainAlignmentRotationTarget;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x4c_ = from.x4c_;
  to.x50_ = from.x50_;
  to.x54_ = from.x54_;
  to.x55_ = from.x55_;
  to.x56_ = from.x56_;
  to.x57_ = from.x57_;
  to.x58_ = from.x58_;
}

SLdrTerrainAlignment SLdrTerrainAlignment::MakeCopy(const SLdrTerrainAlignment& from) {
  SLdrTerrainAlignment copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrTerrainAlignment);
