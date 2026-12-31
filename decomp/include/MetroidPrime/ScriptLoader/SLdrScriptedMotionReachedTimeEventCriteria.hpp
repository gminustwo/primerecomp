#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrScriptedMotionReachedTimeEventCriteria final : STypedefInterfaceProperties {
  uint x8_;
  ELdrScriptedMotionReachedTimeDirection mScriptedMotionReachedTimeDirection;

  SLdrScriptedMotionReachedTimeEventCriteria();
  SLdrScriptedMotionReachedTimeEventCriteria(SLdrScriptedMotionReachedTimeEventCriteria&& other) = default;
  ~SLdrScriptedMotionReachedTimeEventCriteria() override;
  SLdrScriptedMotionReachedTimeEventCriteria& operator=(SLdrScriptedMotionReachedTimeEventCriteria&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionReachedTimeEventCriteria& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionReachedTimeEventCriteria& from, SLdrScriptedMotionReachedTimeEventCriteria& to);
  static SLdrScriptedMotionReachedTimeEventCriteria MakeCopy(const SLdrScriptedMotionReachedTimeEventCriteria& from);
};
CHECK_SIZEOF(SLdrScriptedMotionReachedTimeEventCriteria, 0x10);
