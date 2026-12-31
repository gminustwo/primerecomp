#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrColorActionPayload final : STypedefInterfaceProperties {
  CColor4f x8_;

  SLdrColorActionPayload();
  SLdrColorActionPayload(SLdrColorActionPayload&& other) = default;
  ~SLdrColorActionPayload() override;
  SLdrColorActionPayload& operator=(SLdrColorActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrColorActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorActionPayload& from, SLdrColorActionPayload& to);
  static SLdrColorActionPayload MakeCopy(const SLdrColorActionPayload& from);
};
CHECK_SIZEOF(SLdrColorActionPayload, 0x18);
