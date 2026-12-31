#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWindImpulseData final {
  CVector3f x0_;
  CVector3f xc_;
  ELdrWindImpulseChannel mWindImpulseChannel;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  ELdrWindImpulsePosition mWindImpulsePosition;
  float x30_;
  float x34_;
  float x38_;
  float x3c_;
  float x40_;
  bool x44_;

  SLdrWindImpulseData();
  SLdrWindImpulseData(SLdrWindImpulseData&& other) = default;
  ~SLdrWindImpulseData();
  SLdrWindImpulseData& operator=(SLdrWindImpulseData&& other) = default;

  static void Load(SLdrWindImpulseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWindImpulseData& from, SLdrWindImpulseData& to);
  static SLdrWindImpulseData MakeCopy(const SLdrWindImpulseData& from);
};
CHECK_SIZEOF(SLdrWindImpulseData, 0x48);
