#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVisor_MP1Typedef final {
  int mMask;
  bool x4_;
  bool x5_;
  bool mScanPassthrough;

  SLdrVisor_MP1Typedef();
  SLdrVisor_MP1Typedef(SLdrVisor_MP1Typedef&& other) = default;
  ~SLdrVisor_MP1Typedef();
  SLdrVisor_MP1Typedef& operator=(SLdrVisor_MP1Typedef&& other) = default;

  static void Load(SLdrVisor_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVisor_MP1Typedef& from, SLdrVisor_MP1Typedef& to);
  static SLdrVisor_MP1Typedef MakeCopy(const SLdrVisor_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrVisor_MP1Typedef, 0x8);
