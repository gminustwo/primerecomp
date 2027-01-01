#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPhaseDriverLinkData final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  bool xc_;

  SLdrPhaseDriverLinkData();
  SLdrPhaseDriverLinkData(SLdrPhaseDriverLinkData&& other) = default;
  ~SLdrPhaseDriverLinkData() override;
  SLdrPhaseDriverLinkData& operator=(SLdrPhaseDriverLinkData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPhaseDriverLinkData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhaseDriverLinkData& from, SLdrPhaseDriverLinkData& to);
  static SLdrPhaseDriverLinkData MakeCopy(const SLdrPhaseDriverLinkData& from);
};
CHECK_SIZEOF(SLdrPhaseDriverLinkData, 0x10);
