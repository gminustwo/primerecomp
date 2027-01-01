#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCommandImageMapping final {
  CDataEnumValue x0_;
  CObjectId x4_;

  SLdrCommandImageMapping();
  SLdrCommandImageMapping(SLdrCommandImageMapping&& other) = default;
  ~SLdrCommandImageMapping();
  SLdrCommandImageMapping& operator=(SLdrCommandImageMapping&& other) = default;

  static void Load(SLdrCommandImageMapping& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommandImageMapping& from, SLdrCommandImageMapping& to);
  static SLdrCommandImageMapping MakeCopy(const SLdrCommandImageMapping& from);
};
CHECK_SIZEOF(SLdrCommandImageMapping, 0x14);
