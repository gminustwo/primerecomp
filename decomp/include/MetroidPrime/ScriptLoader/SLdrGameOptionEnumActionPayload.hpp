#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameOptionEnumActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;

  SLdrGameOptionEnumActionPayload();
  SLdrGameOptionEnumActionPayload(SLdrGameOptionEnumActionPayload&& other) = default;
  ~SLdrGameOptionEnumActionPayload() override;
  SLdrGameOptionEnumActionPayload& operator=(SLdrGameOptionEnumActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrGameOptionEnumActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameOptionEnumActionPayload& from, SLdrGameOptionEnumActionPayload& to);
  static SLdrGameOptionEnumActionPayload MakeCopy(const SLdrGameOptionEnumActionPayload& from);
};
CHECK_SIZEOF(SLdrGameOptionEnumActionPayload, 0x10);
