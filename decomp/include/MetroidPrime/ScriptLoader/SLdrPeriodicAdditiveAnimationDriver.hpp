#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPeriodicAdditiveAnimation.hpp"

struct SLdrPeriodicAdditiveAnimationDriver final : SGOComponentProperties {
  CObjectId x8_;
  TSLdrVector< SLdrPeriodicAdditiveAnimation > x18_;

  SLdrPeriodicAdditiveAnimationDriver();
  SLdrPeriodicAdditiveAnimationDriver(SLdrPeriodicAdditiveAnimationDriver&& other) = default;
  ~SLdrPeriodicAdditiveAnimationDriver() override;
  SLdrPeriodicAdditiveAnimationDriver& operator=(SLdrPeriodicAdditiveAnimationDriver&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPeriodicAdditiveAnimationDriver& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPeriodicAdditiveAnimationDriver& from, SLdrPeriodicAdditiveAnimationDriver& to);
  static SLdrPeriodicAdditiveAnimationDriver MakeCopy(const SLdrPeriodicAdditiveAnimationDriver& from);
};
CHECK_SIZEOF(SLdrPeriodicAdditiveAnimationDriver, 0x40);
