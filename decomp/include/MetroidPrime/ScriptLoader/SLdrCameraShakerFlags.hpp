#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraShakerFlags final {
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

  SLdrCameraShakerFlags();
  SLdrCameraShakerFlags(SLdrCameraShakerFlags&& other) = default;
  ~SLdrCameraShakerFlags();
  SLdrCameraShakerFlags& operator=(SLdrCameraShakerFlags&& other) = default;

  static void Load(SLdrCameraShakerFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShakerFlags& from, SLdrCameraShakerFlags& to);
  static SLdrCameraShakerFlags MakeCopy(const SLdrCameraShakerFlags& from);
};
CHECK_SIZEOF(SLdrCameraShakerFlags, 0xd);
