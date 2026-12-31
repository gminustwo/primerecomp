#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCinematic final : SGOComponentProperties {
  bool x8_;
  bool x9_;

  SLdrCinematic();
  SLdrCinematic(SLdrCinematic&& other) = default;
  ~SLdrCinematic() override;
  SLdrCinematic& operator=(SLdrCinematic&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCinematic& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCinematic& from, SLdrCinematic& to);
  static SLdrCinematic MakeCopy(const SLdrCinematic& from);
};
CHECK_SIZEOF(SLdrCinematic, 0x10);
