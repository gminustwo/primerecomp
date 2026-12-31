#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFootprintRenderData final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;
  CObjectId x30_;
  CColor4f x40_;
  uint x50_;
  bool x54_;
  bool x55_;

  SLdrFootprintRenderData();
  SLdrFootprintRenderData(SLdrFootprintRenderData&& other) = default;
  ~SLdrFootprintRenderData();
  SLdrFootprintRenderData& operator=(SLdrFootprintRenderData&& other) = default;

  static void Load(SLdrFootprintRenderData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFootprintRenderData& from, SLdrFootprintRenderData& to);
  static SLdrFootprintRenderData MakeCopy(const SLdrFootprintRenderData& from);
};
CHECK_SIZEOF(SLdrFootprintRenderData, 0x58);
