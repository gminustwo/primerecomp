#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScreenSpaceAO final : SGOComponentProperties {
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;

  SLdrScreenSpaceAO();
  SLdrScreenSpaceAO(SLdrScreenSpaceAO&& other) = default;
  ~SLdrScreenSpaceAO() override;
  SLdrScreenSpaceAO& operator=(SLdrScreenSpaceAO&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrScreenSpaceAO& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScreenSpaceAO& from, SLdrScreenSpaceAO& to);
  static SLdrScreenSpaceAO MakeCopy(const SLdrScreenSpaceAO& from);
};
CHECK_SIZEOF(SLdrScreenSpaceAO, 0x20);
