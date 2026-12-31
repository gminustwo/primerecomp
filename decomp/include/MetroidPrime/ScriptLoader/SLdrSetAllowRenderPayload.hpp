#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSetAllowRenderPayload final : STypedefInterfaceProperties {
  bool x8_;

  SLdrSetAllowRenderPayload();
  SLdrSetAllowRenderPayload(SLdrSetAllowRenderPayload&& other) = default;
  ~SLdrSetAllowRenderPayload() override;
  SLdrSetAllowRenderPayload& operator=(SLdrSetAllowRenderPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrSetAllowRenderPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSetAllowRenderPayload& from, SLdrSetAllowRenderPayload& to);
  static SLdrSetAllowRenderPayload MakeCopy(const SLdrSetAllowRenderPayload& from);
};
CHECK_SIZEOF(SLdrSetAllowRenderPayload, 0x10);
