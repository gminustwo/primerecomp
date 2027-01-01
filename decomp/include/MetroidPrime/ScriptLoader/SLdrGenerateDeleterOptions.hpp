#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGenerateDeleterOptions final {
  uint x0_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;

  SLdrGenerateDeleterOptions();
  SLdrGenerateDeleterOptions(SLdrGenerateDeleterOptions&& other) = default;
  ~SLdrGenerateDeleterOptions();
  SLdrGenerateDeleterOptions& operator=(SLdrGenerateDeleterOptions&& other) = default;

  static void Load(SLdrGenerateDeleterOptions& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGenerateDeleterOptions& from, SLdrGenerateDeleterOptions& to);
  static SLdrGenerateDeleterOptions MakeCopy(const SLdrGenerateDeleterOptions& from);
};
CHECK_SIZEOF(SLdrGenerateDeleterOptions, 0x8);
