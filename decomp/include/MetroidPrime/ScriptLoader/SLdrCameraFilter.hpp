#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCameraFilter final : SGOComponentProperties {
  CColor4f x8_;
  CObjectId x18_;
  ELdrCameraFilterType mCameraFilterType;
  float mEnableFilterTime;
  float mDisableFilterTime;
  bool x34_;
  bool x35_;

  SLdrCameraFilter();
  SLdrCameraFilter(SLdrCameraFilter&& other) = default;
  ~SLdrCameraFilter() override;
  SLdrCameraFilter& operator=(SLdrCameraFilter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraFilter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraFilter& from, SLdrCameraFilter& to);
  static SLdrCameraFilter MakeCopy(const SLdrCameraFilter& from);
};
CHECK_SIZEOF(SLdrCameraFilter, 0x38);
