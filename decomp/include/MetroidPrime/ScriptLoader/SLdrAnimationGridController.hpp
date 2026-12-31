#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnimationGridController final : SGOComponentProperties {
  CObjectId x8_;
  rstl::string x18_;
  rstl::rc_ptr< STypedefInterfaceProperties > x30_;
  bool x40_;

  SLdrAnimationGridController();
  SLdrAnimationGridController(SLdrAnimationGridController&& other) = default;
  ~SLdrAnimationGridController() override;
  SLdrAnimationGridController& operator=(SLdrAnimationGridController&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnimationGridController& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnimationGridController& from, SLdrAnimationGridController& to);
  static SLdrAnimationGridController MakeCopy(const SLdrAnimationGridController& from);
};
CHECK_SIZEOF(SLdrAnimationGridController, 0x48);
