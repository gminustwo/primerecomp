#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightGoboAnim.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLightGoboRadialAnim.hpp"

struct SLdrLightGobo final {
  CObjectId x0_;
  SLdrLightGoboAnim mLightGoboAnim;
  SLdrLightGoboRadialAnim mLightGoboRadialAnim;
  bool x70_;

  SLdrLightGobo();
  SLdrLightGobo(SLdrLightGobo&& other) = default;
  ~SLdrLightGobo();
  SLdrLightGobo& operator=(SLdrLightGobo&& other) = default;

  static void Load(SLdrLightGobo& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLightGobo& from, SLdrLightGobo& to);
  static SLdrLightGobo MakeCopy(const SLdrLightGobo& from);
};
CHECK_SIZEOF(SLdrLightGobo, 0x74);
