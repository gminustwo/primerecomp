#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrNearVisible final : SGOComponentProperties {
  CVector3f x8_;
  uint x14_;
  uint x18_;
  float x1c_;
  bool x20_;
  bool x21_;
  bool x22_;
  bool x23_;
  bool x24_;

  SLdrNearVisible();
  SLdrNearVisible(SLdrNearVisible&& other) = default;
  ~SLdrNearVisible() override;
  SLdrNearVisible& operator=(SLdrNearVisible&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNearVisible& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNearVisible& from, SLdrNearVisible& to);
  static SLdrNearVisible MakeCopy(const SLdrNearVisible& from);
};
CHECK_SIZEOF(SLdrNearVisible, 0x28);
