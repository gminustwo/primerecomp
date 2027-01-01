#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerVisorMP1EventCriteria final : STypedefInterfaceProperties {
  ELdrPlayerVisorMP1 mPlayerVisorMP1;

  SLdrPlayerVisorMP1EventCriteria();
  SLdrPlayerVisorMP1EventCriteria(SLdrPlayerVisorMP1EventCriteria&& other) = default;
  ~SLdrPlayerVisorMP1EventCriteria() override;
  SLdrPlayerVisorMP1EventCriteria& operator=(SLdrPlayerVisorMP1EventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPlayerVisorMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerVisorMP1EventCriteria& from, SLdrPlayerVisorMP1EventCriteria& to);
  static SLdrPlayerVisorMP1EventCriteria MakeCopy(const SLdrPlayerVisorMP1EventCriteria& from);
};
CHECK_SIZEOF(SLdrPlayerVisorMP1EventCriteria, 0x10);
