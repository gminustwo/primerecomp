#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRenderStaticModelFlags final {
  bool x0_;
  bool x1_;
  bool x2_;
  bool x3_;
  bool x4_;
  bool x5_;
  bool x6_;
  bool x7_;
  bool x8_;
  bool x9_;
  bool xa_;
  bool xb_;
  bool xc_;
  bool xd_;

  SLdrRenderStaticModelFlags();
  SLdrRenderStaticModelFlags(SLdrRenderStaticModelFlags&& other) = default;
  ~SLdrRenderStaticModelFlags();
  SLdrRenderStaticModelFlags& operator=(SLdrRenderStaticModelFlags&& other) = default;

  static void Load(SLdrRenderStaticModelFlags& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRenderStaticModelFlags& from, SLdrRenderStaticModelFlags& to);
  static SLdrRenderStaticModelFlags MakeCopy(const SLdrRenderStaticModelFlags& from);
};
CHECK_SIZEOF(SLdrRenderStaticModelFlags, 0xe);
