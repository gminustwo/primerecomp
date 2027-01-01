#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFactionResponse.hpp"

struct SLdrFactionResponsePayload final : STypedefInterfaceProperties {
  SLdrFactionResponse mFactionResponse;

  SLdrFactionResponsePayload();
  SLdrFactionResponsePayload(SLdrFactionResponsePayload&& other) = default;
  ~SLdrFactionResponsePayload() override;
  SLdrFactionResponsePayload& operator=(SLdrFactionResponsePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrFactionResponsePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFactionResponsePayload& from, SLdrFactionResponsePayload& to);
  static SLdrFactionResponsePayload MakeCopy(const SLdrFactionResponsePayload& from);
};
CHECK_SIZEOF(SLdrFactionResponsePayload, 0x10);
