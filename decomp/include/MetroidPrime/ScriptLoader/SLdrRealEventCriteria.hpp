#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRealEventCriteria final : STypedefInterfaceProperties {
  uint x8_;

  SLdrRealEventCriteria();
  SLdrRealEventCriteria(SLdrRealEventCriteria&& other) = default;
  ~SLdrRealEventCriteria() override;
  SLdrRealEventCriteria& operator=(SLdrRealEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrRealEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRealEventCriteria& from, SLdrRealEventCriteria& to);
  static SLdrRealEventCriteria MakeCopy(const SLdrRealEventCriteria& from);
};
CHECK_SIZEOF(SLdrRealEventCriteria, 0x10);
