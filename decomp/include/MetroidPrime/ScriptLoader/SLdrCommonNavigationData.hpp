#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCommonNavigationData final {
  CDataEnumValue x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  float x20_;
  float x24_;
  float x28_;
  float x2c_;
  bool x30_;
  bool x31_;
  bool x32_;

  SLdrCommonNavigationData();
  SLdrCommonNavigationData(SLdrCommonNavigationData&& other) = default;
  ~SLdrCommonNavigationData();
  SLdrCommonNavigationData& operator=(SLdrCommonNavigationData&& other) = default;

  static void Load(SLdrCommonNavigationData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCommonNavigationData& from, SLdrCommonNavigationData& to);
  static SLdrCommonNavigationData MakeCopy(const SLdrCommonNavigationData& from);
};
CHECK_SIZEOF(SLdrCommonNavigationData, 0x34);
