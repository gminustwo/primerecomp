#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrThermalVisorLooseData final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  float x40_;
  float x44_;
  int x48_;
  int x4c_;
  bool x50_;
  bool x51_;
  bool x52_;
  bool x53_;

  SLdrThermalVisorLooseData();
  SLdrThermalVisorLooseData(SLdrThermalVisorLooseData&& other) = default;
  ~SLdrThermalVisorLooseData();
  SLdrThermalVisorLooseData& operator=(SLdrThermalVisorLooseData&& other) = default;

  static void Load(SLdrThermalVisorLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrThermalVisorLooseData& from, SLdrThermalVisorLooseData& to);
  static SLdrThermalVisorLooseData MakeCopy(const SLdrThermalVisorLooseData& from);
};
CHECK_SIZEOF(SLdrThermalVisorLooseData, 0x54);
