#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureProjectileLauncher final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  ELdrProjectileLauncherTargetInaccuracy mProjectileLauncherTargetInaccuracy;
  float x8c_;
  float x90_;
  float x94_;
  bool x98_;
  bool x99_;

  SLdrCreatureProjectileLauncher();
  SLdrCreatureProjectileLauncher(SLdrCreatureProjectileLauncher&& other) = default;
  ~SLdrCreatureProjectileLauncher() override;
  SLdrCreatureProjectileLauncher& operator=(SLdrCreatureProjectileLauncher&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureProjectileLauncher& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureProjectileLauncher& from, SLdrCreatureProjectileLauncher& to);
  static SLdrCreatureProjectileLauncher MakeCopy(const SLdrCreatureProjectileLauncher& from);
};
CHECK_SIZEOF(SLdrCreatureProjectileLauncher, 0xa0);
