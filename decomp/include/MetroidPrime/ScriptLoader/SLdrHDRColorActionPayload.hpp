#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHDRColorActionPayload final : STypedefInterfaceProperties {
  CColor4f x8_;

  SLdrHDRColorActionPayload();
  SLdrHDRColorActionPayload(SLdrHDRColorActionPayload&& other) = default;
  ~SLdrHDRColorActionPayload() override;
  SLdrHDRColorActionPayload& operator=(SLdrHDRColorActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrHDRColorActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHDRColorActionPayload& from, SLdrHDRColorActionPayload& to);
  static SLdrHDRColorActionPayload MakeCopy(const SLdrHDRColorActionPayload& from);
};
CHECK_SIZEOF(SLdrHDRColorActionPayload, 0x18);
