#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrGameAreaMemorySetup final {
  int x0_;
  uint x4_;
  int x8_;
  uint xc_;
  int x10_;
  uint x14_;
  int x18_;
  uint x1c_;
  int x20_;
  uint x24_;
  uint x28_;
  int x2c_;
  uint x30_;
  int x34_;
  uint x38_;
  int x3c_;
  uint x40_;

  SLdrGameAreaMemorySetup();
  SLdrGameAreaMemorySetup(SLdrGameAreaMemorySetup&& other) = default;
  ~SLdrGameAreaMemorySetup();
  SLdrGameAreaMemorySetup& operator=(SLdrGameAreaMemorySetup&& other) = default;

  static void Load(SLdrGameAreaMemorySetup& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGameAreaMemorySetup& from, SLdrGameAreaMemorySetup& to);
  static SLdrGameAreaMemorySetup MakeCopy(const SLdrGameAreaMemorySetup& from);
};
CHECK_SIZEOF(SLdrGameAreaMemorySetup, 0x44);
