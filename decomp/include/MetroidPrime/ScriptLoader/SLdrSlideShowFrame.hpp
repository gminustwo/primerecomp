#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSlideShowFrame final {
  CObjectId x0_;
  rstl::string x10_;
  CObjectId x28_;
  uint x38_;

  SLdrSlideShowFrame();
  SLdrSlideShowFrame(SLdrSlideShowFrame&& other) = default;
  ~SLdrSlideShowFrame();
  SLdrSlideShowFrame& operator=(SLdrSlideShowFrame&& other) = default;

  static void Load(SLdrSlideShowFrame& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSlideShowFrame& from, SLdrSlideShowFrame& to);
  static SLdrSlideShowFrame MakeCopy(const SLdrSlideShowFrame& from);
};
CHECK_SIZEOF(SLdrSlideShowFrame, 0x40);
