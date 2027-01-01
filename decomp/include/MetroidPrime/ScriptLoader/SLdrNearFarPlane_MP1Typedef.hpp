#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNearFarPlane_MP1Typedef final {
  float mNearPlane;
  float mFarPlane;

  SLdrNearFarPlane_MP1Typedef();
  SLdrNearFarPlane_MP1Typedef(SLdrNearFarPlane_MP1Typedef&& other) = default;
  ~SLdrNearFarPlane_MP1Typedef();
  SLdrNearFarPlane_MP1Typedef& operator=(SLdrNearFarPlane_MP1Typedef&& other) = default;

  static void Load(SLdrNearFarPlane_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNearFarPlane_MP1Typedef& from, SLdrNearFarPlane_MP1Typedef& to);
  static SLdrNearFarPlane_MP1Typedef MakeCopy(const SLdrNearFarPlane_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrNearFarPlane_MP1Typedef, 0x8);
