#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRumbleEffectData final {
  CDataEnumValue x0_;
  CObjectId x4_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  CMayaSpline x88_;
  CMayaSpline xc0_;
  CMayaSpline xf8_;
  CMayaSpline x130_;
  CMayaSpline x168_;
  CMayaSpline x1a0_;
  CMayaSpline x1d8_;
  CMayaSpline x210_;
  CMayaSpline x248_;
  CMayaSpline x280_;
  CMayaSpline x2b8_;
  CMayaSpline x2f0_;
  float x328_;
  float x32c_;
  bool x330_;
  bool x331_;
  bool x332_;

  SLdrRumbleEffectData();
  SLdrRumbleEffectData(SLdrRumbleEffectData&& other) = default;
  ~SLdrRumbleEffectData();
  SLdrRumbleEffectData& operator=(SLdrRumbleEffectData&& other) = default;

  static void Load(SLdrRumbleEffectData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRumbleEffectData& from, SLdrRumbleEffectData& to);
  static SLdrRumbleEffectData MakeCopy(const SLdrRumbleEffectData& from);
};
CHECK_SIZEOF(SLdrRumbleEffectData, 0x338);
