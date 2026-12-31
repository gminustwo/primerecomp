#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIntEventCriteria final : STypedefInterfaceProperties {
  uint x8_;

  SLdrIntEventCriteria();
  SLdrIntEventCriteria(SLdrIntEventCriteria&& other) = default;
  ~SLdrIntEventCriteria() override;
  SLdrIntEventCriteria& operator=(SLdrIntEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrIntEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIntEventCriteria& from, SLdrIntEventCriteria& to);
  static SLdrIntEventCriteria MakeCopy(const SLdrIntEventCriteria& from);
};
CHECK_SIZEOF(SLdrIntEventCriteria, 0x10);
