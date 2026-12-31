#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrWindImpulseCompleteEventCriteria final : STypedefInterfaceProperties {
  ELdrWindImpulseChannel mWindImpulseChannel;

  SLdrWindImpulseCompleteEventCriteria();
  SLdrWindImpulseCompleteEventCriteria(SLdrWindImpulseCompleteEventCriteria&& other) = default;
  ~SLdrWindImpulseCompleteEventCriteria() override;
  SLdrWindImpulseCompleteEventCriteria& operator=(SLdrWindImpulseCompleteEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrWindImpulseCompleteEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrWindImpulseCompleteEventCriteria& from, SLdrWindImpulseCompleteEventCriteria& to);
  static SLdrWindImpulseCompleteEventCriteria MakeCopy(const SLdrWindImpulseCompleteEventCriteria& from);
};
CHECK_SIZEOF(SLdrWindImpulseCompleteEventCriteria, 0x10);
