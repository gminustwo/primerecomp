#include "MetroidPrime/ScriptLoader/SLdrTemplateManager.hpp"

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

SLdrTemplateManager::SLdrTemplateManager() {}

SLdrTemplateManager::~SLdrTemplateManager() {}

void SLdrTemplateManager::Load(CInputStream&, CScriptLoadContext&) {}

rstl::memory_description SLdrTemplateManager::CalculateAllocatedMemorySize(CInputStream&) {
  SLdrTemplateManager properties;
  return rstl::memory_description();
}

SLDR_COMPONENT(SLdrTemplateManager);
