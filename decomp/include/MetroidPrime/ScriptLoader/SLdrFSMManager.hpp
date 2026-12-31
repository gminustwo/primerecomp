#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFSMVariableOverride.hpp"

struct SLdrFSMManager final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< SLdrFSMVariableOverride > x18_;
  bool x40_;
  bool x41_;

  SLdrFSMManager();
  SLdrFSMManager(SLdrFSMManager&& other) = default;
  ~SLdrFSMManager() override;
  SLdrFSMManager& operator=(SLdrFSMManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrFSMManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFSMManager& from, SLdrFSMManager& to);
  static SLdrFSMManager MakeCopy(const SLdrFSMManager& from);
};
CHECK_SIZEOF(SLdrFSMManager, 0x48);
