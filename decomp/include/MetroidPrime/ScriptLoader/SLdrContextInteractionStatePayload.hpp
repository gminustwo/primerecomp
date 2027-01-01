#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrContextInteractionStatePayload final : STypedefInterfaceProperties {
  ELdrContextInteractionState mContextInteractionState;

  SLdrContextInteractionStatePayload();
  SLdrContextInteractionStatePayload(SLdrContextInteractionStatePayload&& other) = default;
  ~SLdrContextInteractionStatePayload() override;
  SLdrContextInteractionStatePayload& operator=(SLdrContextInteractionStatePayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrContextInteractionStatePayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionStatePayload& from, SLdrContextInteractionStatePayload& to);
  static SLdrContextInteractionStatePayload MakeCopy(const SLdrContextInteractionStatePayload& from);
};
CHECK_SIZEOF(SLdrContextInteractionStatePayload, 0x10);
