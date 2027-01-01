#pragma once

#include "MetroidPrime/ScriptLoader/SGOComponentProperties.hpp"
#include "rstl/owned_memory.hpp"

// It has nothing in it, and doesn't read anything either.
struct SLdrTemplateManager : SGOComponentProperties {
  SLdrTemplateManager();
  ~SLdrTemplateManager() override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
};
CHECK_SIZEOF(SLdrTemplateManager, 0x8);
