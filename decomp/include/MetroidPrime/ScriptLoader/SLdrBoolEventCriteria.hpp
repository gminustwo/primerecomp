#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrBoolEventCriteria final : STypedefInterfaceProperties {
  bool x8_;

  SLdrBoolEventCriteria();
  SLdrBoolEventCriteria(SLdrBoolEventCriteria&& other) = default;
  ~SLdrBoolEventCriteria() override;
  SLdrBoolEventCriteria& operator=(SLdrBoolEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrBoolEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrBoolEventCriteria& from, SLdrBoolEventCriteria& to);
  static SLdrBoolEventCriteria MakeCopy(const SLdrBoolEventCriteria& from);
};
CHECK_SIZEOF(SLdrBoolEventCriteria, 0x10);
