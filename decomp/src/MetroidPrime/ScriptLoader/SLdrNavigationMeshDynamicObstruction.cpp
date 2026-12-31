// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshDynamicObstruction.hpp"

SLdrNavigationMeshDynamicObstruction::SLdrNavigationMeshDynamicObstruction()
: mPathFindObstructionType(ELdrPathFindObstructionType(0))
, x40_(0.25f)
, x44_(1.0f)
, x48_(true)
, x49_(true)
, x4a_(false) {}

SLdrNavigationMeshDynamicObstruction::~SLdrNavigationMeshDynamicObstruction() {}

void SLdrNavigationMeshDynamicObstruction::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationMeshDynamicObstruction::Load(SLdrNavigationMeshDynamicObstruction& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x921ba633:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    case 0x417278a0:
      SLdrPathFindRegionFlags::Load(to.mPathFindRegionFlags, in, context);
      break;
    case 0x463ed47e:
      to.mPathFindObstructionType = LdrToEnum_PathFindObstructionType(in);
      break;
    case 0x10970e99:
      to.x40_ = in.ReadReal32();
      break;
    case 0x3f7b580b:
      to.x44_ = in.ReadReal32();
      break;
    case 0xa6902e79:
      to.x48_ = in.ReadBool();
      break;
    case 0x40372206:
      to.x49_ = in.ReadBool();
      break;
    case 0x49b0e95f:
      to.x4a_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationMeshDynamicObstruction::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x921ba633:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0x417278a0:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationMeshDynamicObstruction::DeepCopyTo(const SLdrNavigationMeshDynamicObstruction& from, SLdrNavigationMeshDynamicObstruction& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
  SLdrPathFindRegionFlags::DeepCopyTo(from.mPathFindRegionFlags, to.mPathFindRegionFlags);
  to.mPathFindObstructionType = from.mPathFindObstructionType;
  to.x40_ = from.x40_;
  to.x44_ = from.x44_;
  to.x48_ = from.x48_;
  to.x49_ = from.x49_;
  to.x4a_ = from.x4a_;
}

SLdrNavigationMeshDynamicObstruction SLdrNavigationMeshDynamicObstruction::MakeCopy(const SLdrNavigationMeshDynamicObstruction& from) {
  SLdrNavigationMeshDynamicObstruction copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationMeshDynamicObstruction);
