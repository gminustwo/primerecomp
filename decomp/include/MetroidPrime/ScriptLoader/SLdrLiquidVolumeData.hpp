#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrLiquidVolumeData final {
  CDataEnumValue x0_;
  CMayaSpline x8_;
  CMayaSpline x40_;
  ELdrMaterialTypeEnum mMaterialTypeEnum;
  float x7c_;
  bool x80_;

  SLdrLiquidVolumeData();
  SLdrLiquidVolumeData(SLdrLiquidVolumeData&& other) = default;
  ~SLdrLiquidVolumeData();
  SLdrLiquidVolumeData& operator=(SLdrLiquidVolumeData&& other) = default;

  static void Load(SLdrLiquidVolumeData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrLiquidVolumeData& from, SLdrLiquidVolumeData& to);
  static SLdrLiquidVolumeData MakeCopy(const SLdrLiquidVolumeData& from);
};
CHECK_SIZEOF(SLdrLiquidVolumeData, 0x88);
