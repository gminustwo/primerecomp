#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScannable_MP1Typedef final {
  CObjectId mScanId;
  bool x10_;

  SLdrScannable_MP1Typedef();
  SLdrScannable_MP1Typedef(SLdrScannable_MP1Typedef&& other) = default;
  ~SLdrScannable_MP1Typedef();
  SLdrScannable_MP1Typedef& operator=(SLdrScannable_MP1Typedef&& other) = default;

  static void Load(SLdrScannable_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScannable_MP1Typedef& from, SLdrScannable_MP1Typedef& to);
  static SLdrScannable_MP1Typedef MakeCopy(const SLdrScannable_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrScannable_MP1Typedef, 0x14);
