#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameOptionIntActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  uint xc_;

  SLdrGameOptionIntActionPayload();
  SLdrGameOptionIntActionPayload(SLdrGameOptionIntActionPayload&& other) = default;
  ~SLdrGameOptionIntActionPayload() override;
  SLdrGameOptionIntActionPayload& operator=(SLdrGameOptionIntActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrGameOptionIntActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionIntActionPayload& from, SLdrGameOptionIntActionPayload& to);
  static SLdrGameOptionIntActionPayload MakeCopy(const SLdrGameOptionIntActionPayload& from);
};
CHECK_SIZEOF(SLdrGameOptionIntActionPayload, 0x10);
