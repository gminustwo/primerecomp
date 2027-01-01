#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrFactionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrFactionPayload();
  SLdrFactionPayload(SLdrFactionPayload&& other) = default;
  ~SLdrFactionPayload() override;
  SLdrFactionPayload& operator=(SLdrFactionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrFactionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFactionPayload& from, SLdrFactionPayload& to);
  static SLdrFactionPayload MakeCopy(const SLdrFactionPayload& from);
};
CHECK_SIZEOF(SLdrFactionPayload, 0x10);
