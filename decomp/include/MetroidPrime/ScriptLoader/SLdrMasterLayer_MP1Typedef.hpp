#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMasterLayer_MP1Typedef final {
  CObjectId x0_;
  rstl::string x10_;

  SLdrMasterLayer_MP1Typedef();
  SLdrMasterLayer_MP1Typedef(SLdrMasterLayer_MP1Typedef&& other) = default;
  ~SLdrMasterLayer_MP1Typedef();
  SLdrMasterLayer_MP1Typedef& operator=(SLdrMasterLayer_MP1Typedef&& other) = default;

  static void Load(SLdrMasterLayer_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMasterLayer_MP1Typedef& from, SLdrMasterLayer_MP1Typedef& to);
  static SLdrMasterLayer_MP1Typedef MakeCopy(const SLdrMasterLayer_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrMasterLayer_MP1Typedef, 0x28);
