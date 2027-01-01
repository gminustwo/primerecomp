#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControlCommandSpoof final {
  CDataEnumValue x0_;
  CMayaSpline mSpline;

  SLdrControlCommandSpoof();
  SLdrControlCommandSpoof(SLdrControlCommandSpoof&& other) = default;
  ~SLdrControlCommandSpoof();
  SLdrControlCommandSpoof& operator=(SLdrControlCommandSpoof&& other) = default;

  static void Load(SLdrControlCommandSpoof& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControlCommandSpoof& from, SLdrControlCommandSpoof& to);
  static SLdrControlCommandSpoof MakeCopy(const SLdrControlCommandSpoof& from);
};
CHECK_SIZEOF(SLdrControlCommandSpoof, 0x40);
