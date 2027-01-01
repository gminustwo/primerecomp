#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrChoreographyColorEventCriteria final : STypedefInterfaceProperties {
  ELdrChoreographyColor mChoreographyColor;

  SLdrChoreographyColorEventCriteria();
  SLdrChoreographyColorEventCriteria(SLdrChoreographyColorEventCriteria&& other) = default;
  ~SLdrChoreographyColorEventCriteria() override;
  SLdrChoreographyColorEventCriteria& operator=(SLdrChoreographyColorEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrChoreographyColorEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrChoreographyColorEventCriteria& from, SLdrChoreographyColorEventCriteria& to);
  static SLdrChoreographyColorEventCriteria MakeCopy(const SLdrChoreographyColorEventCriteria& from);
};
CHECK_SIZEOF(SLdrChoreographyColorEventCriteria, 0x10);
