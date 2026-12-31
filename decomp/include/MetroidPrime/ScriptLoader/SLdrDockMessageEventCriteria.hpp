#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDockMessageEventCriteria final : STypedefInterfaceProperties {
  CDataEnumValue x8_;

  SLdrDockMessageEventCriteria();
  SLdrDockMessageEventCriteria(SLdrDockMessageEventCriteria&& other) = default;
  ~SLdrDockMessageEventCriteria() override;
  SLdrDockMessageEventCriteria& operator=(SLdrDockMessageEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDockMessageEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDockMessageEventCriteria& from, SLdrDockMessageEventCriteria& to);
  static SLdrDockMessageEventCriteria MakeCopy(const SLdrDockMessageEventCriteria& from);
};
CHECK_SIZEOF(SLdrDockMessageEventCriteria, 0x10);
