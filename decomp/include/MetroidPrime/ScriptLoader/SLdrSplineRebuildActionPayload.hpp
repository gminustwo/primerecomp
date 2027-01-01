#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSplineRebuildActionPayload final : STypedefInterfaceProperties {
  ELdrSplineRebuildOption mSplineRebuildOption;

  SLdrSplineRebuildActionPayload();
  SLdrSplineRebuildActionPayload(SLdrSplineRebuildActionPayload&& other) = default;
  ~SLdrSplineRebuildActionPayload() override;
  SLdrSplineRebuildActionPayload& operator=(SLdrSplineRebuildActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSplineRebuildActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSplineRebuildActionPayload& from, SLdrSplineRebuildActionPayload& to);
  static SLdrSplineRebuildActionPayload MakeCopy(const SLdrSplineRebuildActionPayload& from);
};
CHECK_SIZEOF(SLdrSplineRebuildActionPayload, 0x10);
