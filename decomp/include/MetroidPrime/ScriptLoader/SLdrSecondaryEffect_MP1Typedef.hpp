#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSecondaryEffect_MP1Typedef final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  CObjectId x50_;
  CObjectId x60_;
  CObjectId x70_;
  bool x80_;

  SLdrSecondaryEffect_MP1Typedef();
  SLdrSecondaryEffect_MP1Typedef(SLdrSecondaryEffect_MP1Typedef&& other) = default;
  ~SLdrSecondaryEffect_MP1Typedef();
  SLdrSecondaryEffect_MP1Typedef& operator=(SLdrSecondaryEffect_MP1Typedef&& other) = default;

  static void Load(SLdrSecondaryEffect_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSecondaryEffect_MP1Typedef& from, SLdrSecondaryEffect_MP1Typedef& to);
  static SLdrSecondaryEffect_MP1Typedef MakeCopy(const SLdrSecondaryEffect_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrSecondaryEffect_MP1Typedef, 0x84);
