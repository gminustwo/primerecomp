#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraShakerEnvelope final {
  CMayaSpline x0_;
  CMayaSpline x38_;
  ELdrCameraShakeShape mCameraShakeShape;

  SLdrCameraShakerEnvelope();
  SLdrCameraShakerEnvelope(SLdrCameraShakerEnvelope&& other) = default;
  ~SLdrCameraShakerEnvelope();
  SLdrCameraShakerEnvelope& operator=(SLdrCameraShakerEnvelope&& other) = default;

  static void Load(SLdrCameraShakerEnvelope& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShakerEnvelope& from, SLdrCameraShakerEnvelope& to);
  static SLdrCameraShakerEnvelope MakeCopy(const SLdrCameraShakerEnvelope& from);
};
CHECK_SIZEOF(SLdrCameraShakerEnvelope, 0x78);
