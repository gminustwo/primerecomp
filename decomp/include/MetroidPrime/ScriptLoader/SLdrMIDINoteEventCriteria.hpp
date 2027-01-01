#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMIDINoteEventCriteriaElement.hpp"

struct SLdrMIDINoteEventCriteria final : STypedefInterfaceProperties {
  TSLdrVector< SLdrMIDINoteEventCriteriaElement > x8_;
  uint x30_;

  SLdrMIDINoteEventCriteria();
  SLdrMIDINoteEventCriteria(SLdrMIDINoteEventCriteria&& other) = default;
  ~SLdrMIDINoteEventCriteria() override;
  SLdrMIDINoteEventCriteria& operator=(SLdrMIDINoteEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrMIDINoteEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDINoteEventCriteria& from, SLdrMIDINoteEventCriteria& to);
  static SLdrMIDINoteEventCriteria MakeCopy(const SLdrMIDINoteEventCriteria& from);
};
CHECK_SIZEOF(SLdrMIDINoteEventCriteria, 0x38);
