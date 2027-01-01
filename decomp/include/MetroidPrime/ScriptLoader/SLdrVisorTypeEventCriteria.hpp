#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrVisorTypeEventCriteria final : STypedefInterfaceProperties {
  ELdrVisorType mVisorType;

  SLdrVisorTypeEventCriteria();
  SLdrVisorTypeEventCriteria(SLdrVisorTypeEventCriteria&& other) = default;
  ~SLdrVisorTypeEventCriteria() override;
  SLdrVisorTypeEventCriteria& operator=(SLdrVisorTypeEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrVisorTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVisorTypeEventCriteria& from, SLdrVisorTypeEventCriteria& to);
  static SLdrVisorTypeEventCriteria MakeCopy(const SLdrVisorTypeEventCriteria& from);
};
CHECK_SIZEOF(SLdrVisorTypeEventCriteria, 0x10);
