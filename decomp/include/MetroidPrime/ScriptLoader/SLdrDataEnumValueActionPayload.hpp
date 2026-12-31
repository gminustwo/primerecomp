#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDataEnumValueActionPayload final : STypedefInterfaceProperties {
  CDataEnumValue mValue;

  SLdrDataEnumValueActionPayload();
  SLdrDataEnumValueActionPayload(SLdrDataEnumValueActionPayload&& other) = default;
  ~SLdrDataEnumValueActionPayload() override;
  SLdrDataEnumValueActionPayload& operator=(SLdrDataEnumValueActionPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDataEnumValueActionPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDataEnumValueActionPayload& from, SLdrDataEnumValueActionPayload& to);
  static SLdrDataEnumValueActionPayload MakeCopy(const SLdrDataEnumValueActionPayload& from);
};
CHECK_SIZEOF(SLdrDataEnumValueActionPayload, 0x10);
