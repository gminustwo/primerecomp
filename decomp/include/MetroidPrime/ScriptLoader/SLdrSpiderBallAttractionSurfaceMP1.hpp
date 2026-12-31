#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpiderBallAttractionSurfaceMP1 final : SGOComponentProperties {
  float x8_;

  SLdrSpiderBallAttractionSurfaceMP1();
  SLdrSpiderBallAttractionSurfaceMP1(SLdrSpiderBallAttractionSurfaceMP1&& other) = default;
  ~SLdrSpiderBallAttractionSurfaceMP1() override;
  SLdrSpiderBallAttractionSurfaceMP1& operator=(SLdrSpiderBallAttractionSurfaceMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpiderBallAttractionSurfaceMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpiderBallAttractionSurfaceMP1& from, SLdrSpiderBallAttractionSurfaceMP1& to);
  static SLdrSpiderBallAttractionSurfaceMP1 MakeCopy(const SLdrSpiderBallAttractionSurfaceMP1& from);
};
CHECK_SIZEOF(SLdrSpiderBallAttractionSurfaceMP1, 0x10);
