#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChannelContributionModifiers final {
  float x0_;
  float x4_;
  float x8_;
  uint xc_;

  SLdrChannelContributionModifiers();
  SLdrChannelContributionModifiers(SLdrChannelContributionModifiers&& other) = default;
  ~SLdrChannelContributionModifiers();
  SLdrChannelContributionModifiers& operator=(SLdrChannelContributionModifiers&& other) = default;

  static void Load(SLdrChannelContributionModifiers& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChannelContributionModifiers& from, SLdrChannelContributionModifiers& to);
  static SLdrChannelContributionModifiers MakeCopy(const SLdrChannelContributionModifiers& from);
};
CHECK_SIZEOF(SLdrChannelContributionModifiers, 0x10);
