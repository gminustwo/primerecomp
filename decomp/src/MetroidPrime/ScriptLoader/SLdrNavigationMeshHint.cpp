// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshHint.hpp"

SLdrNavigationMeshHint::SLdrNavigationMeshHint()
: mPathFindObstructionType(ELdrPathFindObstructionType(0))
, x58_(false)
, x59_(false)
, x5a_(false)
, x5b_(false) {}

SLdrNavigationMeshHint::~SLdrNavigationMeshHint() {}

void SLdrNavigationMeshHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationMeshHint::Load(SLdrNavigationMeshHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6ba4ffde:
      SLdrPathFindRegionFlags::Load(to.x8_, in, context);
      break;
    case 0xaea01206:
      SLdrPathFindCreatureFilterFlags::Load(to.mPathFindCreatureFilterFlags, in, context);
      break;
    case 0x2546ef17:
      NScriptLoader::LoadTypedefs(to.x20_, in, context);
      break;
    case 0xf9f0713c:
      SLdrPathFindRegionFlags::Load(to.x48_, in, context);
      break;
    case 0x354483e1:
      to.mPathFindObstructionType = LdrToEnum_PathFindObstructionType(in);
      break;
    case 0x20c8e456:
      to.x58_ = in.ReadBool();
      break;
    case 0x1788b976:
      to.x59_ = in.ReadBool();
      break;
    case 0xdbf61773:
      to.x5a_ = in.ReadBool();
      break;
    case 0x4b059715:
      to.x5b_ = in.ReadBool();
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationMeshHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0x6ba4ffde:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0xaea01206:
      size += SLdrPathFindCreatureFilterFlags::CalculateAllocatedMemorySize(in);
      break;
    case 0x2546ef17:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    case 0xf9f0713c:
      size += SLdrPathFindRegionFlags::CalculateAllocatedMemorySize(in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationMeshHint::DeepCopyTo(const SLdrNavigationMeshHint& from, SLdrNavigationMeshHint& to) {
  SLdrPathFindRegionFlags::DeepCopyTo(from.x8_, to.x8_);
  SLdrPathFindCreatureFilterFlags::DeepCopyTo(from.mPathFindCreatureFilterFlags, to.mPathFindCreatureFilterFlags);
  NScriptLoader::DeepCopy(from.x20_, to.x20_);
  SLdrPathFindRegionFlags::DeepCopyTo(from.x48_, to.x48_);
  to.mPathFindObstructionType = from.mPathFindObstructionType;
  to.x58_ = from.x58_;
  to.x59_ = from.x59_;
  to.x5a_ = from.x5a_;
  to.x5b_ = from.x5b_;
}

SLdrNavigationMeshHint SLdrNavigationMeshHint::MakeCopy(const SLdrNavigationMeshHint& from) {
  SLdrNavigationMeshHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationMeshHint);
