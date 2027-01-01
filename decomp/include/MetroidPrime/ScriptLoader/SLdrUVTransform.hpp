#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrUVTransform final : SGOComponentProperties {
  CMayaSpline mSpline;
  uint x40_;
  uint x44_;
  bool x48_;
  bool x49_;
  bool x4a_;

  SLdrUVTransform();
  SLdrUVTransform(SLdrUVTransform&& other) = default;
  ~SLdrUVTransform() override;
  SLdrUVTransform& operator=(SLdrUVTransform&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrUVTransform& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrUVTransform& from, SLdrUVTransform& to);
  static SLdrUVTransform MakeCopy(const SLdrUVTransform& from);
};
CHECK_SIZEOF(SLdrUVTransform, 0x50);
