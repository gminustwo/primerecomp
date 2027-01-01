#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrStreamedMovie final : SGOComponentProperties {
  CObjectId x8_;
  float x18_;
  float x1c_;
  uint x20_;
  uint x24_;
  bool x28_;
  bool x29_;
  bool x2a_;

  SLdrStreamedMovie();
  SLdrStreamedMovie(SLdrStreamedMovie&& other) = default;
  ~SLdrStreamedMovie() override;
  SLdrStreamedMovie& operator=(SLdrStreamedMovie&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrStreamedMovie& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrStreamedMovie& from, SLdrStreamedMovie& to);
  static SLdrStreamedMovie MakeCopy(const SLdrStreamedMovie& from);
};
CHECK_SIZEOF(SLdrStreamedMovie, 0x30);
