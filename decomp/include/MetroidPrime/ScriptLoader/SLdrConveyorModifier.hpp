#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrConveyorModifier final : SGOComponentProperties {
  CVector3f x8_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  TSLdrVector< rstl::string > x88_;
  TSLdrVector< rstl::string > xb0_;
  uint xd8_;
  uint xdc_;
  uint xe0_;
  uint xe4_;
  bool xe8_;
  bool xe9_;

  SLdrConveyorModifier();
  SLdrConveyorModifier(SLdrConveyorModifier&& other) = default;
  ~SLdrConveyorModifier() override;
  SLdrConveyorModifier& operator=(SLdrConveyorModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrConveyorModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrConveyorModifier& from, SLdrConveyorModifier& to);
  static SLdrConveyorModifier MakeCopy(const SLdrConveyorModifier& from);
};
CHECK_SIZEOF(SLdrConveyorModifier, 0xf0);
