#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProjectedShadowBlob final : SGOComponentProperties {
  CObjectId x8_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;

  SLdrProjectedShadowBlob();
  SLdrProjectedShadowBlob(SLdrProjectedShadowBlob&& other) = default;
  ~SLdrProjectedShadowBlob() override;
  SLdrProjectedShadowBlob& operator=(SLdrProjectedShadowBlob&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrProjectedShadowBlob& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectedShadowBlob& from, SLdrProjectedShadowBlob& to);
  static SLdrProjectedShadowBlob MakeCopy(const SLdrProjectedShadowBlob& from);
};
CHECK_SIZEOF(SLdrProjectedShadowBlob, 0x28);
