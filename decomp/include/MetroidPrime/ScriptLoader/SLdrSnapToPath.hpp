#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSnapToPath final : SGOComponentProperties {
  CVector3f x8_;
  uint x14_;
  uint x18_;
  bool x1c_;
  bool x1d_;
  bool x1e_;
  bool x1f_;

  SLdrSnapToPath();
  SLdrSnapToPath(SLdrSnapToPath&& other) = default;
  ~SLdrSnapToPath() override;
  SLdrSnapToPath& operator=(SLdrSnapToPath&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSnapToPath& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSnapToPath& from, SLdrSnapToPath& to);
  static SLdrSnapToPath MakeCopy(const SLdrSnapToPath& from);
};
CHECK_SIZEOF(SLdrSnapToPath, 0x20);
