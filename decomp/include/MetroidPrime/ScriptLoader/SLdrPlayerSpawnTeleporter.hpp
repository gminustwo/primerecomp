#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerSpawnTeleporter final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;
  float x30_;
  float x34_;
  bool x38_;
  bool x39_;

  SLdrPlayerSpawnTeleporter();
  SLdrPlayerSpawnTeleporter(SLdrPlayerSpawnTeleporter&& other) = default;
  ~SLdrPlayerSpawnTeleporter() override;
  SLdrPlayerSpawnTeleporter& operator=(SLdrPlayerSpawnTeleporter&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerSpawnTeleporter& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerSpawnTeleporter& from, SLdrPlayerSpawnTeleporter& to);
  static SLdrPlayerSpawnTeleporter MakeCopy(const SLdrPlayerSpawnTeleporter& from);
};
CHECK_SIZEOF(SLdrPlayerSpawnTeleporter, 0x40);
