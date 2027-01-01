#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrShockWave final : SGOComponentProperties {
  CObjectId x8_;
  float x18_;
  float x1c_;
  uint x20_;
  float x24_;
  float x28_;
  float x2c_;
  uint x30_;
  float x34_;
  float x38_;
  bool x3c_;
  bool x3d_;
  bool x3e_;

  SLdrShockWave();
  SLdrShockWave(SLdrShockWave&& other) = default;
  ~SLdrShockWave() override;
  SLdrShockWave& operator=(SLdrShockWave&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrShockWave& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrShockWave& from, SLdrShockWave& to);
  static SLdrShockWave MakeCopy(const SLdrShockWave& from);
};
CHECK_SIZEOF(SLdrShockWave, 0x40);
