#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileTypeEventCriteria final : STypedefInterfaceProperties {
  int x8_;

  SLdrProjectileTypeEventCriteria();
  SLdrProjectileTypeEventCriteria(SLdrProjectileTypeEventCriteria&& other) = default;
  ~SLdrProjectileTypeEventCriteria() override;
  SLdrProjectileTypeEventCriteria& operator=(SLdrProjectileTypeEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrProjectileTypeEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileTypeEventCriteria& from, SLdrProjectileTypeEventCriteria& to);
  static SLdrProjectileTypeEventCriteria MakeCopy(const SLdrProjectileTypeEventCriteria& from);
};
CHECK_SIZEOF(SLdrProjectileTypeEventCriteria, 0x10);
