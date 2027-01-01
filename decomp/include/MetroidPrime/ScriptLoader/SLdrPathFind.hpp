#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindNavigationParameters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionParameters.hpp"

struct SLdrPathFind final : SGOComponentProperties {
  SLdrPathFindRegionParameters mPathFindRegionParameters;
  SLdrPathFindNavigationParameters mPathFindNavigationParameters;
  bool x98_;
  bool x99_;
  bool x9a_;

  SLdrPathFind();
  SLdrPathFind(SLdrPathFind&& other) = default;
  ~SLdrPathFind() override;
  SLdrPathFind& operator=(SLdrPathFind&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPathFind& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFind& from, SLdrPathFind& to);
  static SLdrPathFind MakeCopy(const SLdrPathFind& from);
};
CHECK_SIZEOF(SLdrPathFind, 0xa0);
