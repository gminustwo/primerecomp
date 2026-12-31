#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderTextureFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;

  SLdrRenderTextureFlags();
  SLdrRenderTextureFlags(SLdrRenderTextureFlags&& other) = default;
  ~SLdrRenderTextureFlags();
  SLdrRenderTextureFlags& operator=(SLdrRenderTextureFlags&& other) = default;

  static void Load(SLdrRenderTextureFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderTextureFlags& from, SLdrRenderTextureFlags& to);
  static SLdrRenderTextureFlags MakeCopy(const SLdrRenderTextureFlags& from);
};
CHECK_SIZEOF(SLdrRenderTextureFlags, 0x7);
