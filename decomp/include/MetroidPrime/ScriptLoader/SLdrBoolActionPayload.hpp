#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBoolActionPayload final : STypedefInterfaceProperties {
  bool x8_;

  SLdrBoolActionPayload();
  SLdrBoolActionPayload(SLdrBoolActionPayload&& other) = default;
  ~SLdrBoolActionPayload() override;
  SLdrBoolActionPayload& operator=(SLdrBoolActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrBoolActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBoolActionPayload& from, SLdrBoolActionPayload& to);
  static SLdrBoolActionPayload MakeCopy(const SLdrBoolActionPayload& from);
};
CHECK_SIZEOF(SLdrBoolActionPayload, 0x10);
