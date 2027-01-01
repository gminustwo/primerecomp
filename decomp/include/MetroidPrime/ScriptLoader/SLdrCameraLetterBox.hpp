#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraLetterBox final : SGOComponentProperties {
  CColor4f x8_;
  float x18_;
  float mEnableLetterboxTime;
  float mDisableLetterboxTime;
  bool x24_;
  bool x25_;

  SLdrCameraLetterBox();
  SLdrCameraLetterBox(SLdrCameraLetterBox&& other) = default;
  ~SLdrCameraLetterBox() override;
  SLdrCameraLetterBox& operator=(SLdrCameraLetterBox&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraLetterBox& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraLetterBox& from, SLdrCameraLetterBox& to);
  static SLdrCameraLetterBox MakeCopy(const SLdrCameraLetterBox& from);
};
CHECK_SIZEOF(SLdrCameraLetterBox, 0x28);
