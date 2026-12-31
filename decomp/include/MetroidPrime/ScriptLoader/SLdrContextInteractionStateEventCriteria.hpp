#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrContextInteractionStateEventCriteria final : STypedefInterfaceProperties {
  ELdrContextInteractionState mContextInteractionState;

  SLdrContextInteractionStateEventCriteria();
  SLdrContextInteractionStateEventCriteria(SLdrContextInteractionStateEventCriteria&& other) = default;
  ~SLdrContextInteractionStateEventCriteria() override;
  SLdrContextInteractionStateEventCriteria& operator=(SLdrContextInteractionStateEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrContextInteractionStateEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrContextInteractionStateEventCriteria& from, SLdrContextInteractionStateEventCriteria& to);
  static SLdrContextInteractionStateEventCriteria MakeCopy(const SLdrContextInteractionStateEventCriteria& from);
};
CHECK_SIZEOF(SLdrContextInteractionStateEventCriteria, 0x10);
