#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSlideShowFrame.hpp"

struct SLdrSlideShow final : SGOComponentProperties {
  TSLdrVector< SLdrSlideShowFrame > x8_;
  CVector3f x30_;
  uint x3c_;
  uint x40_;
  bool x44_;
  bool x45_;

  SLdrSlideShow();
  SLdrSlideShow(SLdrSlideShow&& other) = default;
  ~SLdrSlideShow() override;
  SLdrSlideShow& operator=(SLdrSlideShow&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSlideShow& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSlideShow& from, SLdrSlideShow& to);
  static SLdrSlideShow MakeCopy(const SLdrSlideShow& from);
};
CHECK_SIZEOF(SLdrSlideShow, 0x48);
