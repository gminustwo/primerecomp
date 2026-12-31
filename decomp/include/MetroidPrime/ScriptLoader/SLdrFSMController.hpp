#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"

struct SLdrFSMController final : SGOComponentProperties {
  CObjectId mStateMachine;
  TSLdrVector< SLdrFSMVariableOverride > mVariableOverrides;

  SLdrFSMController();
  SLdrFSMController(SLdrFSMController&& other) = default;
  ~SLdrFSMController() override;
  SLdrFSMController& operator=(SLdrFSMController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFSMController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMController& from, SLdrFSMController& to);
  static SLdrFSMController MakeCopy(const SLdrFSMController& from);
};
CHECK_SIZEOF(SLdrFSMController, 0x40);
