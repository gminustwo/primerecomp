#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrOcclusion final : SGOComponentProperties {
  uint x8_;
  uint xc_;
  uint x10_;

  SLdrOcclusion();
  SLdrOcclusion(SLdrOcclusion&& other) = default;
  ~SLdrOcclusion() override;
  SLdrOcclusion& operator=(SLdrOcclusion&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrOcclusion& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrOcclusion& from, SLdrOcclusion& to);
  static SLdrOcclusion MakeCopy(const SLdrOcclusion& from);
};
CHECK_SIZEOF(SLdrOcclusion, 0x18);
