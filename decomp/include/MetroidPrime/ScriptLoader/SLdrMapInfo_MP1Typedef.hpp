#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMapInfo_MP1Typedef final {
  CObjectId x0_;
  int x10_;
  int x14_;

  SLdrMapInfo_MP1Typedef();
  SLdrMapInfo_MP1Typedef(SLdrMapInfo_MP1Typedef&& other) = default;
  ~SLdrMapInfo_MP1Typedef();
  SLdrMapInfo_MP1Typedef& operator=(SLdrMapInfo_MP1Typedef&& other) = default;

  static void Load(SLdrMapInfo_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMapInfo_MP1Typedef& from, SLdrMapInfo_MP1Typedef& to);
  static SLdrMapInfo_MP1Typedef MakeCopy(const SLdrMapInfo_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrMapInfo_MP1Typedef, 0x18);
