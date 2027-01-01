#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContextInteractionAnimationData.hpp"

struct SLdrContextInteraction final : SGOComponentProperties {
  rstl::string x8_;
  SLdrContextInteractionAnimationData mContextInteractionAnimationData;
  CObjectId xf8_;
  CObjectId x108_;
  uint x118_;
  float x11c_;
  uint x120_;
  float x124_;
  bool x128_;
  bool x129_;
  bool x12a_;
  bool x12b_;
  bool x12c_;
  bool x12d_;

  SLdrContextInteraction();
  SLdrContextInteraction(SLdrContextInteraction&& other) = default;
  ~SLdrContextInteraction() override;
  SLdrContextInteraction& operator=(SLdrContextInteraction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrContextInteraction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteraction& from, SLdrContextInteraction& to);
  static SLdrContextInteraction MakeCopy(const SLdrContextInteraction& from);
};
CHECK_SIZEOF(SLdrContextInteraction, 0x130);
