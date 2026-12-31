#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTunableSoundData final {
  CObjectId x0_;
  CMayaSpline x10_;
  CMayaSpline x48_;
  CMayaSpline x80_;
  bool xb8_;

  SLdrTunableSoundData();
  SLdrTunableSoundData(SLdrTunableSoundData&& other) = default;
  ~SLdrTunableSoundData();
  SLdrTunableSoundData& operator=(SLdrTunableSoundData&& other) = default;

  static void Load(SLdrTunableSoundData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTunableSoundData& from, SLdrTunableSoundData& to);
  static SLdrTunableSoundData MakeCopy(const SLdrTunableSoundData& from);
};
CHECK_SIZEOF(SLdrTunableSoundData, 0xc0);
