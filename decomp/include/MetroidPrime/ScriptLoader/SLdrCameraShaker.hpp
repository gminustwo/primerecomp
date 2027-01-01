#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraShakerData.hpp"

struct SLdrCameraShaker final : SGOComponentProperties {
  TSLdrVector< SLdrCameraShakerData > x8_;

  SLdrCameraShaker();
  SLdrCameraShaker(SLdrCameraShaker&& other) = default;
  ~SLdrCameraShaker() override;
  SLdrCameraShaker& operator=(SLdrCameraShaker&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCameraShaker& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCameraShaker& from, SLdrCameraShaker& to);
  static SLdrCameraShaker MakeCopy(const SLdrCameraShaker& from);
};
CHECK_SIZEOF(SLdrCameraShaker, 0x30);
