#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSurfaceGenerator final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  rstl::rc_ptr< STypedefInterfaceProperties > x18_;
  int x28_;
  int x2c_;
  uint x30_;
  uint x34_;
  uint x38_;
  uint x3c_;
  uint x40_;
  uint x44_;
  uint x48_;
  bool x4c_;
  bool x4d_;
  bool x4e_;
  bool x4f_;
  bool x50_;

  SLdrSurfaceGenerator();
  SLdrSurfaceGenerator(SLdrSurfaceGenerator&& other) = default;
  ~SLdrSurfaceGenerator() override;
  SLdrSurfaceGenerator& operator=(SLdrSurfaceGenerator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSurfaceGenerator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSurfaceGenerator& from, SLdrSurfaceGenerator& to);
  static SLdrSurfaceGenerator MakeCopy(const SLdrSurfaceGenerator& from);
};
CHECK_SIZEOF(SLdrSurfaceGenerator, 0x58);
