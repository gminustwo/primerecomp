#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandMapping final {
  CDataEnumValue x0_;
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;

  SLdrControlCommandMapping();
  SLdrControlCommandMapping(SLdrControlCommandMapping&& other) = default;
  ~SLdrControlCommandMapping();
  SLdrControlCommandMapping& operator=(SLdrControlCommandMapping&& other) = default;

  static void Load(SLdrControlCommandMapping& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandMapping& from, SLdrControlCommandMapping& to);
  static SLdrControlCommandMapping MakeCopy(const SLdrControlCommandMapping& from);
};
CHECK_SIZEOF(SLdrControlCommandMapping, 0x18);
