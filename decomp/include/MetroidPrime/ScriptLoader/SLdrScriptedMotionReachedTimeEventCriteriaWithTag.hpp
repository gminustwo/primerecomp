#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"

struct SLdrScriptedMotionReachedTimeEventCriteriaWithTag final : STypedefInterfaceProperties {
  CDataEnumValue x8_;
  rstl::rc_ptr< SLdrScriptedMotionReachedTimeEventCriteria > x10_;

  SLdrScriptedMotionReachedTimeEventCriteriaWithTag();
  SLdrScriptedMotionReachedTimeEventCriteriaWithTag(SLdrScriptedMotionReachedTimeEventCriteriaWithTag&& other) = default;
  ~SLdrScriptedMotionReachedTimeEventCriteriaWithTag() override;
  SLdrScriptedMotionReachedTimeEventCriteriaWithTag& operator=(SLdrScriptedMotionReachedTimeEventCriteriaWithTag&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrScriptedMotionReachedTimeEventCriteriaWithTag& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& from, SLdrScriptedMotionReachedTimeEventCriteriaWithTag& to);
  static SLdrScriptedMotionReachedTimeEventCriteriaWithTag MakeCopy(const SLdrScriptedMotionReachedTimeEventCriteriaWithTag& from);
};
CHECK_SIZEOF(SLdrScriptedMotionReachedTimeEventCriteriaWithTag, 0x20);
