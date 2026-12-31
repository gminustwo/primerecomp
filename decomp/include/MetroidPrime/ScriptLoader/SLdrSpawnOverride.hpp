#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSpawnOverride final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  bool x24_;
  bool x25_;
  bool x26_;
  bool x27_;
  bool x28_;
  bool x29_;
  bool x2a_;
  bool x2b_;

  SLdrSpawnOverride();
  SLdrSpawnOverride(SLdrSpawnOverride&& other) = default;
  ~SLdrSpawnOverride();
  SLdrSpawnOverride& operator=(SLdrSpawnOverride&& other) = default;

  static void Load(SLdrSpawnOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpawnOverride& from, SLdrSpawnOverride& to);
  static SLdrSpawnOverride MakeCopy(const SLdrSpawnOverride& from);
};
CHECK_SIZEOF(SLdrSpawnOverride, 0x2c);
