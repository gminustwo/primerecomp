#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathFindRegionFlags.hpp"

struct SLdrNavigationAreaLink final : SGOComponentProperties {
  SLdrPathFindRegionFlags mPathFindRegionFlags;
  CStringCRC32 x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  bool x30_;
  bool x31_;
  bool x32_;
  bool x33_;
  bool x34_;

  SLdrNavigationAreaLink();
  SLdrNavigationAreaLink(SLdrNavigationAreaLink&& other) = default;
  ~SLdrNavigationAreaLink() override;
  SLdrNavigationAreaLink& operator=(SLdrNavigationAreaLink&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrNavigationAreaLink& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrNavigationAreaLink& from, SLdrNavigationAreaLink& to);
  static SLdrNavigationAreaLink MakeCopy(const SLdrNavigationAreaLink& from);
};
CHECK_SIZEOF(SLdrNavigationAreaLink, 0x38);
