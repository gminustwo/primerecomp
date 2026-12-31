#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrControllerAction final : SGOComponentProperties {
  CDataEnumValue x8_;
  uint xc_;
  uint x10_;
  uint x14_;
  bool x18_;
  bool x19_;
  bool x1a_;
  bool x1b_;
  bool x1c_;
  bool x1d_;
  bool x1e_;
  bool x1f_;

  SLdrControllerAction();
  SLdrControllerAction(SLdrControllerAction&& other) = default;
  ~SLdrControllerAction() override;
  SLdrControllerAction& operator=(SLdrControllerAction&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrControllerAction& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrControllerAction& from, SLdrControllerAction& to);
  static SLdrControllerAction MakeCopy(const SLdrControllerAction& from);
};
CHECK_SIZEOF(SLdrControllerAction, 0x20);
