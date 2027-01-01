#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColorBlindLooseData final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  CObjectId x50_;
  CObjectId x60_;
  CObjectId x70_;
  CObjectId x80_;
  CObjectId x90_;

  SLdrColorBlindLooseData();
  SLdrColorBlindLooseData(SLdrColorBlindLooseData&& other) = default;
  ~SLdrColorBlindLooseData();
  SLdrColorBlindLooseData& operator=(SLdrColorBlindLooseData&& other) = default;

  static void Load(SLdrColorBlindLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorBlindLooseData& from, SLdrColorBlindLooseData& to);
  static SLdrColorBlindLooseData MakeCopy(const SLdrColorBlindLooseData& from);
};
CHECK_SIZEOF(SLdrColorBlindLooseData, 0xa0);
