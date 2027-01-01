#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPostureEventCriteria final : STypedefInterfaceProperties {
  ELdrPosture mPosture;

  SLdrPostureEventCriteria();
  SLdrPostureEventCriteria(SLdrPostureEventCriteria&& other) = default;
  ~SLdrPostureEventCriteria() override;
  SLdrPostureEventCriteria& operator=(SLdrPostureEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPostureEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPostureEventCriteria& from, SLdrPostureEventCriteria& to);
  static SLdrPostureEventCriteria MakeCopy(const SLdrPostureEventCriteria& from);
};
CHECK_SIZEOF(SLdrPostureEventCriteria, 0x10);
