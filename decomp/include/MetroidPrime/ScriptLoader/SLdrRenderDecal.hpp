#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderDecal final : SGOComponentProperties {
  CObjectId x8_;
  float x18_;
  float x1c_;
  uint x20_;
  bool x24_;
  bool x25_;
  bool x26_;
  bool x27_;

  SLdrRenderDecal();
  SLdrRenderDecal(SLdrRenderDecal&& other) = default;
  ~SLdrRenderDecal() override;
  SLdrRenderDecal& operator=(SLdrRenderDecal&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrRenderDecal& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderDecal& from, SLdrRenderDecal& to);
  static SLdrRenderDecal MakeCopy(const SLdrRenderDecal& from);
};
CHECK_SIZEOF(SLdrRenderDecal, 0x28);
