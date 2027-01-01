#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDataEnumValueLinkData final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrDataEnumValueLinkData();
  SLdrDataEnumValueLinkData(SLdrDataEnumValueLinkData&& other) = default;
  ~SLdrDataEnumValueLinkData() override;
  SLdrDataEnumValueLinkData& operator=(SLdrDataEnumValueLinkData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDataEnumValueLinkData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDataEnumValueLinkData& from, SLdrDataEnumValueLinkData& to);
  static SLdrDataEnumValueLinkData MakeCopy(const SLdrDataEnumValueLinkData& from);
};
CHECK_SIZEOF(SLdrDataEnumValueLinkData, 0x10);
