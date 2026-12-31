#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"

struct SLdrRender final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  SLdrModelLightingData mModelLightingData;
  ELdrRenderTargetScene mRenderTargetScene;
  uint x34_;
  bool x38_;
  bool x39_;

  SLdrRender();
  SLdrRender(SLdrRender&& other) = default;
  ~SLdrRender() override;
  SLdrRender& operator=(SLdrRender&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRender& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRender& from, SLdrRender& to);
  static SLdrRender MakeCopy(const SLdrRender& from);
};
CHECK_SIZEOF(SLdrRender, 0x40);
