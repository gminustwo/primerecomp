#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFlags_MP1Typedef final {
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
  bool x16_;

  SLdrFlags_MP1Typedef();
  SLdrFlags_MP1Typedef(SLdrFlags_MP1Typedef&& other) = default;
  ~SLdrFlags_MP1Typedef();
  SLdrFlags_MP1Typedef& operator=(SLdrFlags_MP1Typedef&& other) = default;

  static void Load(SLdrFlags_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFlags_MP1Typedef& from, SLdrFlags_MP1Typedef& to);
  static SLdrFlags_MP1Typedef MakeCopy(const SLdrFlags_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrFlags_MP1Typedef, 0x17);
