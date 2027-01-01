#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGibManager final : SGOComponentProperties {
  int x8_;
  float xc_;
  int x10_;
  int x14_;
  float x18_;

  SLdrGibManager();
  SLdrGibManager(SLdrGibManager&& other) = default;
  ~SLdrGibManager() override;
  SLdrGibManager& operator=(SLdrGibManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGibManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGibManager& from, SLdrGibManager& to);
  static SLdrGibManager MakeCopy(const SLdrGibManager& from);
};
CHECK_SIZEOF(SLdrGibManager, 0x20);
