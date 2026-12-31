#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerSteeringStateData final {
  float x0_;
  float x4_;
  float x8_;

  SLdrPlayerSteeringStateData();
  SLdrPlayerSteeringStateData(SLdrPlayerSteeringStateData&& other) = default;
  ~SLdrPlayerSteeringStateData();
  SLdrPlayerSteeringStateData& operator=(SLdrPlayerSteeringStateData&& other) = default;

  static void Load(SLdrPlayerSteeringStateData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerSteeringStateData& from, SLdrPlayerSteeringStateData& to);
  static SLdrPlayerSteeringStateData MakeCopy(const SLdrPlayerSteeringStateData& from);
};
CHECK_SIZEOF(SLdrPlayerSteeringStateData, 0xc);
