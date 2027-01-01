#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealActionPayload final : STypedefInterfaceProperties {
  float mValue;

  SLdrRealActionPayload();
  SLdrRealActionPayload(SLdrRealActionPayload&& other) = default;
  ~SLdrRealActionPayload() override;
  SLdrRealActionPayload& operator=(SLdrRealActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRealActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealActionPayload& from, SLdrRealActionPayload& to);
  static SLdrRealActionPayload MakeCopy(const SLdrRealActionPayload& from);
};
CHECK_SIZEOF(SLdrRealActionPayload, 0x10);
