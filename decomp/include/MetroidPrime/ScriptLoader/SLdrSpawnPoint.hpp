#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpawnPoint final : SGOComponentProperties {
  rstl::rc_ptr< STypedefInterfaceProperties > x8_;
  bool x18_;
  bool x19_;
  bool x1a_;
  bool x1b_;
  bool x1c_;
  bool x1d_;

  SLdrSpawnPoint();
  SLdrSpawnPoint(SLdrSpawnPoint&& other) = default;
  ~SLdrSpawnPoint() override;
  SLdrSpawnPoint& operator=(SLdrSpawnPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpawnPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpawnPoint& from, SLdrSpawnPoint& to);
  static SLdrSpawnPoint MakeCopy(const SLdrSpawnPoint& from);
};
CHECK_SIZEOF(SLdrSpawnPoint, 0x20);
