#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealCompareActionPayload final : STypedefInterfaceProperties {
  ELdrRelationalOperator mRelationalOperator;
  uint xc_;

  SLdrRealCompareActionPayload();
  SLdrRealCompareActionPayload(SLdrRealCompareActionPayload&& other) = default;
  ~SLdrRealCompareActionPayload() override;
  SLdrRealCompareActionPayload& operator=(SLdrRealCompareActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRealCompareActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealCompareActionPayload& from, SLdrRealCompareActionPayload& to);
  static SLdrRealCompareActionPayload MakeCopy(const SLdrRealCompareActionPayload& from);
};
CHECK_SIZEOF(SLdrRealCompareActionPayload, 0x10);
