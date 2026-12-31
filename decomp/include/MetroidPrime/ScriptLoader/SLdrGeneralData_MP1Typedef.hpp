#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGeneralData_MP1Typedef final {
  float mDuration;
  float mSfxDist;

  SLdrGeneralData_MP1Typedef();
  SLdrGeneralData_MP1Typedef(SLdrGeneralData_MP1Typedef&& other) = default;
  ~SLdrGeneralData_MP1Typedef();
  SLdrGeneralData_MP1Typedef& operator=(SLdrGeneralData_MP1Typedef&& other) = default;

  static void Load(SLdrGeneralData_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGeneralData_MP1Typedef& from, SLdrGeneralData_MP1Typedef& to);
  static SLdrGeneralData_MP1Typedef MakeCopy(const SLdrGeneralData_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrGeneralData_MP1Typedef, 0x8);
