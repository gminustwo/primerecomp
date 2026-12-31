#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScanStateEventMP1EventCriteria final : STypedefInterfaceProperties {
  ELdrScanStateEventMP1 mScanStateEventMP1;

  SLdrScanStateEventMP1EventCriteria();
  SLdrScanStateEventMP1EventCriteria(SLdrScanStateEventMP1EventCriteria&& other) = default;
  ~SLdrScanStateEventMP1EventCriteria() override;
  SLdrScanStateEventMP1EventCriteria& operator=(SLdrScanStateEventMP1EventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScanStateEventMP1EventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScanStateEventMP1EventCriteria& from, SLdrScanStateEventMP1EventCriteria& to);
  static SLdrScanStateEventMP1EventCriteria MakeCopy(const SLdrScanStateEventMP1EventCriteria& from);
};
CHECK_SIZEOF(SLdrScanStateEventMP1EventCriteria, 0x10);
