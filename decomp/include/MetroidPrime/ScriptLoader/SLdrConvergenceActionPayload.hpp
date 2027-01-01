#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"

struct SLdrConvergenceActionPayload final : STypedefInterfaceProperties {
  SLdrConvergence mConvergence;

  SLdrConvergenceActionPayload();
  SLdrConvergenceActionPayload(SLdrConvergenceActionPayload&& other) = default;
  ~SLdrConvergenceActionPayload() override;
  SLdrConvergenceActionPayload& operator=(SLdrConvergenceActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrConvergenceActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConvergenceActionPayload& from, SLdrConvergenceActionPayload& to);
  static SLdrConvergenceActionPayload MakeCopy(const SLdrConvergenceActionPayload& from);
};
CHECK_SIZEOF(SLdrConvergenceActionPayload, 0x38);
