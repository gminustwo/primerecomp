#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSetAnimVisibilityState final : SGOComponentProperties {
  rstl::string x8_;
  rstl::string x20_;
  rstl::string x38_;
  rstl::string x50_;
  rstl::string x68_;
  rstl::string x80_;
  rstl::string x98_;
  rstl::string xb0_;
  rstl::string xc8_;
  rstl::string xe0_;

  SLdrSetAnimVisibilityState();
  SLdrSetAnimVisibilityState(SLdrSetAnimVisibilityState&& other) = default;
  ~SLdrSetAnimVisibilityState() override;
  SLdrSetAnimVisibilityState& operator=(SLdrSetAnimVisibilityState&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSetAnimVisibilityState& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSetAnimVisibilityState& from, SLdrSetAnimVisibilityState& to);
  static SLdrSetAnimVisibilityState MakeCopy(const SLdrSetAnimVisibilityState& from);
};
CHECK_SIZEOF(SLdrSetAnimVisibilityState, 0xf8);
