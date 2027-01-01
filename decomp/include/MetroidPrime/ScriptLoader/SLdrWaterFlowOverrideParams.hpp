#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWaterFlowOverrideParams final {
  CObjectId x0_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;

  SLdrWaterFlowOverrideParams();
  SLdrWaterFlowOverrideParams(SLdrWaterFlowOverrideParams&& other) = default;
  ~SLdrWaterFlowOverrideParams();
  SLdrWaterFlowOverrideParams& operator=(SLdrWaterFlowOverrideParams&& other) = default;

  static void Load(SLdrWaterFlowOverrideParams& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWaterFlowOverrideParams& from, SLdrWaterFlowOverrideParams& to);
  static SLdrWaterFlowOverrideParams MakeCopy(const SLdrWaterFlowOverrideParams& from);
};
CHECK_SIZEOF(SLdrWaterFlowOverrideParams, 0x20);
