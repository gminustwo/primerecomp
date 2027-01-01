#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNavigationMesh final : SGOComponentProperties {
  CObjectId x8_;
  bool x18_;

  SLdrNavigationMesh();
  SLdrNavigationMesh(SLdrNavigationMesh&& other) = default;
  ~SLdrNavigationMesh() override;
  SLdrNavigationMesh& operator=(SLdrNavigationMesh&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationMesh& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationMesh& from, SLdrNavigationMesh& to);
  static SLdrNavigationMesh MakeCopy(const SLdrNavigationMesh& from);
};
CHECK_SIZEOF(SLdrNavigationMesh, 0x20);
