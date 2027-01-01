#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCollisionFilters final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;
  bool xc_;
  bool xd_;
  bool xe_;
  bool xf_;
  bool x10_;
  bool x11_;
  bool x12_;
  bool x13_;
  bool x14_;
  bool x15_;

  SLdrCollisionFilters();
  SLdrCollisionFilters(SLdrCollisionFilters&& other) = default;
  ~SLdrCollisionFilters();
  SLdrCollisionFilters& operator=(SLdrCollisionFilters&& other) = default;

  static void Load(SLdrCollisionFilters& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCollisionFilters& from, SLdrCollisionFilters& to);
  static SLdrCollisionFilters MakeCopy(const SLdrCollisionFilters& from);
};
CHECK_SIZEOF(SLdrCollisionFilters, 0x16);
