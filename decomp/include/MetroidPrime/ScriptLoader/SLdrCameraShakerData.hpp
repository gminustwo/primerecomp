#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerEnvelope.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerFlags.hpp"

struct SLdrCameraShakerData final {
  SLdrCameraShakerFlags mCameraShakerFlags;
  SLdrCameraShakerEnvelope x10_;
  SLdrCameraShakerEnvelope x88_;
  SLdrCameraShakerEnvelope x100_;
  CObjectId x178_;
  float x188_;
  float x18c_;
  uint x190_;

  SLdrCameraShakerData();
  SLdrCameraShakerData(SLdrCameraShakerData&& other) = default;
  ~SLdrCameraShakerData();
  SLdrCameraShakerData& operator=(SLdrCameraShakerData&& other) = default;

  static void Load(SLdrCameraShakerData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShakerData& from, SLdrCameraShakerData& to);
  static SLdrCameraShakerData MakeCopy(const SLdrCameraShakerData& from);
};
CHECK_SIZEOF(SLdrCameraShakerData, 0x198);
