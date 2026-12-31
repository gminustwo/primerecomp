#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTippy final : SGOComponentProperties {
  CMayaSpline x8_;
  CMayaSpline x40_;
  CObjectId x78_;
  CObjectId x88_;
  CObjectId x98_;
  CMayaSpline xa8_;
  CMayaSpline xe0_;
  CMayaSpline x118_;
  CMayaSpline x150_;
  CMayaSpline x188_;
  int x1c0_;
  uint x1c4_;
  uint x1c8_;
  uint x1cc_;
  uint x1d0_;
  uint x1d4_;
  float x1d8_;
  float x1dc_;
  float x1e0_;
  uint x1e4_;
  uint x1e8_;
  float x1ec_;

  SLdrTippy();
  SLdrTippy(SLdrTippy&& other) = default;
  ~SLdrTippy() override;
  SLdrTippy& operator=(SLdrTippy&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTippy& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTippy& from, SLdrTippy& to);
  static SLdrTippy MakeCopy(const SLdrTippy& from);
};
CHECK_SIZEOF(SLdrTippy, 0x1f0);
