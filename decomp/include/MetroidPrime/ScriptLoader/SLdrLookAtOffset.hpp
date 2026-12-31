#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLookAtOffset final {
  CMayaSpline mSideSpline;
  CMayaSpline mForwardSpline;
  CMayaSpline mUpSpline;

  SLdrLookAtOffset();
  SLdrLookAtOffset(SLdrLookAtOffset&& other) = default;
  ~SLdrLookAtOffset();
  SLdrLookAtOffset& operator=(SLdrLookAtOffset&& other) = default;

  static void Load(SLdrLookAtOffset& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLookAtOffset& from, SLdrLookAtOffset& to);
  static SLdrLookAtOffset MakeCopy(const SLdrLookAtOffset& from);
};
CHECK_SIZEOF(SLdrLookAtOffset, 0xa8);
