#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimStartedIndexEventCriteria final : STypedefInterfaceProperties {
  uint x8_;

  SLdrAnimStartedIndexEventCriteria();
  SLdrAnimStartedIndexEventCriteria(SLdrAnimStartedIndexEventCriteria&& other) = default;
  ~SLdrAnimStartedIndexEventCriteria() override;
  SLdrAnimStartedIndexEventCriteria& operator=(SLdrAnimStartedIndexEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrAnimStartedIndexEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimStartedIndexEventCriteria& from, SLdrAnimStartedIndexEventCriteria& to);
  static SLdrAnimStartedIndexEventCriteria MakeCopy(const SLdrAnimStartedIndexEventCriteria& from);
};
CHECK_SIZEOF(SLdrAnimStartedIndexEventCriteria, 0x10);
