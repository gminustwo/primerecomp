#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlaahgraPlantsMP1Runtime final : SGOComponentProperties {
  SLdrFlaahgraPlantsMP1Runtime();
  SLdrFlaahgraPlantsMP1Runtime(SLdrFlaahgraPlantsMP1Runtime&& other) = default;
  ~SLdrFlaahgraPlantsMP1Runtime() override;
  SLdrFlaahgraPlantsMP1Runtime& operator=(SLdrFlaahgraPlantsMP1Runtime&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFlaahgraPlantsMP1Runtime& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlaahgraPlantsMP1Runtime& from, SLdrFlaahgraPlantsMP1Runtime& to);
  static SLdrFlaahgraPlantsMP1Runtime MakeCopy(const SLdrFlaahgraPlantsMP1Runtime& from);
};
CHECK_SIZEOF(SLdrFlaahgraPlantsMP1Runtime, 0x8);
