#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrStringActionPayload final : STypedefInterfaceProperties {
  rstl::string x8_;

  SLdrStringActionPayload();
  SLdrStringActionPayload(SLdrStringActionPayload&& other) = default;
  ~SLdrStringActionPayload() override;
  SLdrStringActionPayload& operator=(SLdrStringActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrStringActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrStringActionPayload& from, SLdrStringActionPayload& to);
  static SLdrStringActionPayload MakeCopy(const SLdrStringActionPayload& from);
};
CHECK_SIZEOF(SLdrStringActionPayload, 0x20);
