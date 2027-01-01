#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnalogDriver final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CMayaSpline x78_;
  CMayaSpline xb0_;
  CMayaSpline xe8_;
  CDataEnumValue x120_;
  CDataEnumValue x124_;
  uint x128_;
  float x12c_;
  uint x130_;
  float x134_;
  float x138_;
  float x13c_;
  float x140_;
  bool x144_;
  bool x145_;
  bool x146_;
  bool x147_;
  bool x148_;
  bool x149_;
  bool x14a_;
  bool x14b_;
  bool x14c_;
  bool x14d_;

  SLdrAnalogDriver();
  SLdrAnalogDriver(SLdrAnalogDriver&& other) = default;
  ~SLdrAnalogDriver() override;
  SLdrAnalogDriver& operator=(SLdrAnalogDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnalogDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnalogDriver& from, SLdrAnalogDriver& to);
  static SLdrAnalogDriver MakeCopy(const SLdrAnalogDriver& from);
};
CHECK_SIZEOF(SLdrAnalogDriver, 0x150);
