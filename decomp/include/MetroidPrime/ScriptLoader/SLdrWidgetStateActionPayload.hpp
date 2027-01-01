#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWidgetStateActionPayload final : STypedefInterfaceProperties {
  ELdrUIWidgetState mUIWidgetState;
  bool xc_;

  SLdrWidgetStateActionPayload();
  SLdrWidgetStateActionPayload(SLdrWidgetStateActionPayload&& other) = default;
  ~SLdrWidgetStateActionPayload() override;
  SLdrWidgetStateActionPayload& operator=(SLdrWidgetStateActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrWidgetStateActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWidgetStateActionPayload& from, SLdrWidgetStateActionPayload& to);
  static SLdrWidgetStateActionPayload MakeCopy(const SLdrWidgetStateActionPayload& from);
};
CHECK_SIZEOF(SLdrWidgetStateActionPayload, 0x10);
