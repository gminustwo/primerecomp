#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPickupEventCriteria final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  CDataEnumValue xc_;

  SLdrPickupEventCriteria();
  SLdrPickupEventCriteria(SLdrPickupEventCriteria&& other) = default;
  ~SLdrPickupEventCriteria() override;
  SLdrPickupEventCriteria& operator=(SLdrPickupEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrPickupEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPickupEventCriteria& from, SLdrPickupEventCriteria& to);
  static SLdrPickupEventCriteria MakeCopy(const SLdrPickupEventCriteria& from);
};
CHECK_SIZEOF(SLdrPickupEventCriteria, 0x10);
