#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIntLinkData final : STypedefInterfaceProperties {
  uint x8_;

  SLdrIntLinkData();
  SLdrIntLinkData(SLdrIntLinkData&& other) = default;
  ~SLdrIntLinkData() override;
  SLdrIntLinkData& operator=(SLdrIntLinkData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrIntLinkData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntLinkData& from, SLdrIntLinkData& to);
  static SLdrIntLinkData MakeCopy(const SLdrIntLinkData& from);
};
CHECK_SIZEOF(SLdrIntLinkData, 0x10);
