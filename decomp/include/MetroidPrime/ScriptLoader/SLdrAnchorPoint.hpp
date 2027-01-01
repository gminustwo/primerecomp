#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAnchorPoint final : SGOComponentProperties {
  CVector3f x8_;
  CVector3f x14_;

  SLdrAnchorPoint();
  SLdrAnchorPoint(SLdrAnchorPoint&& other) = default;
  ~SLdrAnchorPoint() override;
  SLdrAnchorPoint& operator=(SLdrAnchorPoint&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAnchorPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAnchorPoint& from, SLdrAnchorPoint& to);
  static SLdrAnchorPoint MakeCopy(const SLdrAnchorPoint& from);
};
CHECK_SIZEOF(SLdrAnchorPoint, 0x20);
