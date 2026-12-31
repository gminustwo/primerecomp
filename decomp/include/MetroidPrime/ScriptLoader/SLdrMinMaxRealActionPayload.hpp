#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrMinMaxRealActionPayload final : STypedefInterfaceProperties {
  SLdrMinMaxDouble mMinMaxDouble;

  SLdrMinMaxRealActionPayload();
  SLdrMinMaxRealActionPayload(SLdrMinMaxRealActionPayload&& other) = default;
  ~SLdrMinMaxRealActionPayload() override;
  SLdrMinMaxRealActionPayload& operator=(SLdrMinMaxRealActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMinMaxRealActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMinMaxRealActionPayload& from, SLdrMinMaxRealActionPayload& to);
  static SLdrMinMaxRealActionPayload MakeCopy(const SLdrMinMaxRealActionPayload& from);
};
CHECK_SIZEOF(SLdrMinMaxRealActionPayload, 0x10);
