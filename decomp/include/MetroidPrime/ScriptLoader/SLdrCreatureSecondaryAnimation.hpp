#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureSecondaryAnimation final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;

  SLdrCreatureSecondaryAnimation();
  SLdrCreatureSecondaryAnimation(SLdrCreatureSecondaryAnimation&& other) = default;
  ~SLdrCreatureSecondaryAnimation() override;
  SLdrCreatureSecondaryAnimation& operator=(SLdrCreatureSecondaryAnimation&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureSecondaryAnimation& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureSecondaryAnimation& from, SLdrCreatureSecondaryAnimation& to);
  static SLdrCreatureSecondaryAnimation MakeCopy(const SLdrCreatureSecondaryAnimation& from);
};
CHECK_SIZEOF(SLdrCreatureSecondaryAnimation, 0x30);
