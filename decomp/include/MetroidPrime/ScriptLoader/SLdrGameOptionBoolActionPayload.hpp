#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameOptionBoolActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  bool xc_;

  SLdrGameOptionBoolActionPayload();
  SLdrGameOptionBoolActionPayload(SLdrGameOptionBoolActionPayload&& other) = default;
  ~SLdrGameOptionBoolActionPayload() override;
  SLdrGameOptionBoolActionPayload& operator=(SLdrGameOptionBoolActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrGameOptionBoolActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionBoolActionPayload& from, SLdrGameOptionBoolActionPayload& to);
  static SLdrGameOptionBoolActionPayload MakeCopy(const SLdrGameOptionBoolActionPayload& from);
};
CHECK_SIZEOF(SLdrGameOptionBoolActionPayload, 0x10);
