#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAIPostOwner final : SGOComponentProperties {
  SLdrAIPostOwner();
  SLdrAIPostOwner(SLdrAIPostOwner&& other) = default;
  ~SLdrAIPostOwner() override;
  SLdrAIPostOwner& operator=(SLdrAIPostOwner&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAIPostOwner& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIPostOwner& from, SLdrAIPostOwner& to);
  static SLdrAIPostOwner MakeCopy(const SLdrAIPostOwner& from);
};
CHECK_SIZEOF(SLdrAIPostOwner, 0x8);
