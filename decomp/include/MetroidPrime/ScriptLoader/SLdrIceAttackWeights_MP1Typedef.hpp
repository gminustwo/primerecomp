#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrIceAttackWeights_MP1Typedef final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  float x34_;
  bool x38_;

  SLdrIceAttackWeights_MP1Typedef();
  SLdrIceAttackWeights_MP1Typedef(SLdrIceAttackWeights_MP1Typedef&& other) = default;
  ~SLdrIceAttackWeights_MP1Typedef();
  SLdrIceAttackWeights_MP1Typedef& operator=(SLdrIceAttackWeights_MP1Typedef&& other) = default;

  static void Load(SLdrIceAttackWeights_MP1Typedef& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrIceAttackWeights_MP1Typedef& from, SLdrIceAttackWeights_MP1Typedef& to);
  static SLdrIceAttackWeights_MP1Typedef MakeCopy(const SLdrIceAttackWeights_MP1Typedef& from);
};
CHECK_SIZEOF(SLdrIceAttackWeights_MP1Typedef, 0x3c);
