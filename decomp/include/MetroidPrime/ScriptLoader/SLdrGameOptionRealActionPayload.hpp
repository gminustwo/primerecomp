#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameOptionRealActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrGameOptionRealActionPayload();
  SLdrGameOptionRealActionPayload(SLdrGameOptionRealActionPayload&& other) = default;
  ~SLdrGameOptionRealActionPayload() override;
  SLdrGameOptionRealActionPayload& operator=(SLdrGameOptionRealActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrGameOptionRealActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionRealActionPayload& from, SLdrGameOptionRealActionPayload& to);
  static SLdrGameOptionRealActionPayload MakeCopy(const SLdrGameOptionRealActionPayload& from);
};
CHECK_SIZEOF(SLdrGameOptionRealActionPayload, 0x10);
