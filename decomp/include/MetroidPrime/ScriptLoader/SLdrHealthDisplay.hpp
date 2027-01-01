#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHealthDisplay final : SGOComponentProperties {
  CObjectId x8_;
  CMayaSpline x18_;
  CMayaSpline x50_;
  CColor4f x88_;
  CColor4f x98_;
  CColor4f xa8_;
  ELdrHealthDisplayMode mHealthDisplayMode;
  float xbc_;
  float xc0_;
  float xc4_;
  bool xc8_;

  SLdrHealthDisplay();
  SLdrHealthDisplay(SLdrHealthDisplay&& other) = default;
  ~SLdrHealthDisplay() override;
  SLdrHealthDisplay& operator=(SLdrHealthDisplay&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHealthDisplay& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHealthDisplay& from, SLdrHealthDisplay& to);
  static SLdrHealthDisplay MakeCopy(const SLdrHealthDisplay& from);
};
CHECK_SIZEOF(SLdrHealthDisplay, 0xd0);
