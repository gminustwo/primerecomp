#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectileLauncherTargetInaccuracyPayload final : STypedefInterfaceProperties {
  ELdrProjectileLauncherTargetInaccuracy mProjectileLauncherTargetInaccuracy;

  SLdrProjectileLauncherTargetInaccuracyPayload();
  SLdrProjectileLauncherTargetInaccuracyPayload(SLdrProjectileLauncherTargetInaccuracyPayload&& other) = default;
  ~SLdrProjectileLauncherTargetInaccuracyPayload() override;
  SLdrProjectileLauncherTargetInaccuracyPayload& operator=(SLdrProjectileLauncherTargetInaccuracyPayload&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;

  static void Load(SLdrProjectileLauncherTargetInaccuracyPayload& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileLauncherTargetInaccuracyPayload& from, SLdrProjectileLauncherTargetInaccuracyPayload& to);
  static SLdrProjectileLauncherTargetInaccuracyPayload MakeCopy(const SLdrProjectileLauncherTargetInaccuracyPayload& from);
};
CHECK_SIZEOF(SLdrProjectileLauncherTargetInaccuracyPayload, 0x10);
