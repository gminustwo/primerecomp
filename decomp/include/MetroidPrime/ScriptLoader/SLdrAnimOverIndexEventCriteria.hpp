#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimOverIndexEventCriteria final : STypedefInterfaceProperties {
  uint x8_;

  SLdrAnimOverIndexEventCriteria();
  SLdrAnimOverIndexEventCriteria(SLdrAnimOverIndexEventCriteria&& other) = default;
  ~SLdrAnimOverIndexEventCriteria() override;
  SLdrAnimOverIndexEventCriteria& operator=(SLdrAnimOverIndexEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrAnimOverIndexEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimOverIndexEventCriteria& from, SLdrAnimOverIndexEventCriteria& to);
  static SLdrAnimOverIndexEventCriteria MakeCopy(const SLdrAnimOverIndexEventCriteria& from);
};
CHECK_SIZEOF(SLdrAnimOverIndexEventCriteria, 0x10);
