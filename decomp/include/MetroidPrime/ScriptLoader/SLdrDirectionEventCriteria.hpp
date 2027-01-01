#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrDirectionEventCriteria final : STypedefInterfaceProperties {
  ELdrDirection mDirection;

  SLdrDirectionEventCriteria();
  SLdrDirectionEventCriteria(SLdrDirectionEventCriteria&& other) = default;
  ~SLdrDirectionEventCriteria() override;
  SLdrDirectionEventCriteria& operator=(SLdrDirectionEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrDirectionEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrDirectionEventCriteria& from, SLdrDirectionEventCriteria& to);
  static SLdrDirectionEventCriteria MakeCopy(const SLdrDirectionEventCriteria& from);
};
CHECK_SIZEOF(SLdrDirectionEventCriteria, 0x10);
