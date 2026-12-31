#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPathFindNavigationParameters final {
  float x0_;
  float x4_;
  float x8_;
  float xc_;
  float x10_;
  float x14_;
  float x18_;
  float x1c_;
  uint x20_;
  float x24_;
  float x28_;
  float x2c_;
  float x30_;
  bool x34_;
  bool x35_;
  bool x36_;
  bool x37_;
  bool x38_;
  bool x39_;
  bool x3a_;
  bool x3b_;
  bool x3c_;
  bool x3d_;

  SLdrPathFindNavigationParameters();
  SLdrPathFindNavigationParameters(SLdrPathFindNavigationParameters&& other) = default;
  ~SLdrPathFindNavigationParameters();
  SLdrPathFindNavigationParameters& operator=(SLdrPathFindNavigationParameters&& other) = default;

  static void Load(SLdrPathFindNavigationParameters& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPathFindNavigationParameters& from, SLdrPathFindNavigationParameters& to);
  static SLdrPathFindNavigationParameters MakeCopy(const SLdrPathFindNavigationParameters& from);
};
CHECK_SIZEOF(SLdrPathFindNavigationParameters, 0x40);
