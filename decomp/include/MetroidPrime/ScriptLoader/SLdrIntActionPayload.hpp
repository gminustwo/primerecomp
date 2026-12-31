#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIntActionPayload final : STypedefInterfaceProperties {
  uint x8_;

  SLdrIntActionPayload();
  SLdrIntActionPayload(SLdrIntActionPayload&& other) = default;
  ~SLdrIntActionPayload() override;
  SLdrIntActionPayload& operator=(SLdrIntActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrIntActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntActionPayload& from, SLdrIntActionPayload& to);
  static SLdrIntActionPayload MakeCopy(const SLdrIntActionPayload& from);
};
CHECK_SIZEOF(SLdrIntActionPayload, 0x10);
