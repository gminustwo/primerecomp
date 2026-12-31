#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrReflectionProbe final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > x18_;
  float x40_;
  int x44_;
  float x48_;
  float x4c_;

  SLdrReflectionProbe();
  SLdrReflectionProbe(SLdrReflectionProbe&& other) = default;
  ~SLdrReflectionProbe() override;
  SLdrReflectionProbe& operator=(SLdrReflectionProbe&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrReflectionProbe& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrReflectionProbe& from, SLdrReflectionProbe& to);
  static SLdrReflectionProbe MakeCopy(const SLdrReflectionProbe& from);
};
CHECK_SIZEOF(SLdrReflectionProbe, 0x50);
