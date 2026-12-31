#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrNavigationMeshIncludeExcludeHint final : SGOComponentProperties {
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x8_;

  SLdrNavigationMeshIncludeExcludeHint();
  SLdrNavigationMeshIncludeExcludeHint(SLdrNavigationMeshIncludeExcludeHint&& other) = default;
  ~SLdrNavigationMeshIncludeExcludeHint() override;
  SLdrNavigationMeshIncludeExcludeHint& operator=(SLdrNavigationMeshIncludeExcludeHint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationMeshIncludeExcludeHint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationMeshIncludeExcludeHint& from, SLdrNavigationMeshIncludeExcludeHint& to);
  static SLdrNavigationMeshIncludeExcludeHint MakeCopy(const SLdrNavigationMeshIncludeExcludeHint& from);
};
CHECK_SIZEOF(SLdrNavigationMeshIncludeExcludeHint, 0x30);
