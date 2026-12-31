#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseActionPayload final : STypedefInterfaceProperties {
  uint x8_;

  SLdrPhaseActionPayload();
  SLdrPhaseActionPayload(SLdrPhaseActionPayload&& other) = default;
  ~SLdrPhaseActionPayload() override;
  SLdrPhaseActionPayload& operator=(SLdrPhaseActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPhaseActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseActionPayload& from, SLdrPhaseActionPayload& to);
  static SLdrPhaseActionPayload MakeCopy(const SLdrPhaseActionPayload& from);
};
CHECK_SIZEOF(SLdrPhaseActionPayload, 0x10);
