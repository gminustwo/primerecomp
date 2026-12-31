// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/SLdrNavigationMeshIncludeExcludeHint.hpp"

SLdrNavigationMeshIncludeExcludeHint::SLdrNavigationMeshIncludeExcludeHint() {}

SLdrNavigationMeshIncludeExcludeHint::~SLdrNavigationMeshIncludeExcludeHint() {}

void SLdrNavigationMeshIncludeExcludeHint::Load(CInputStream& in, CScriptLoadContext& context) { Load(*this, in, context); }

void SLdrNavigationMeshIncludeExcludeHint::Load(SLdrNavigationMeshIncludeExcludeHint& to, CInputStream& in, CScriptLoadContext& context) {
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb86dea5d:
      NScriptLoader::LoadTypedefs(to.x8_, in, context);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
}

rstl::memory_description SLdrNavigationMeshIncludeExcludeHint::CalculateAllocatedMemorySize(CInputStream& in) {
  rstl::memory_description size;
  const int count = in.ReadUint16();
  for (int i = 0; i < count; ++i) {
    const uint id = in.ReadUint32();
    const ushort bytes = in.ReadUint16();
    switch (id) {
    case 0xb86dea5d:
      NScriptLoader::AddListSize< rstl::rc_ptr< SLdrIPrimitiveShapeData > >(size, in);
      break;
    default:
      in.SkipAhead(bytes);
      break;
    }
  }
  return size;
}

void SLdrNavigationMeshIncludeExcludeHint::DeepCopyTo(const SLdrNavigationMeshIncludeExcludeHint& from, SLdrNavigationMeshIncludeExcludeHint& to) {
  NScriptLoader::DeepCopy(from.x8_, to.x8_);
}

SLdrNavigationMeshIncludeExcludeHint SLdrNavigationMeshIncludeExcludeHint::MakeCopy(const SLdrNavigationMeshIncludeExcludeHint& from) {
  SLdrNavigationMeshIncludeExcludeHint copy;
  DeepCopyTo(from, copy);
  return copy;
}

SLDR_COMPONENT(SLdrNavigationMeshIncludeExcludeHint);
