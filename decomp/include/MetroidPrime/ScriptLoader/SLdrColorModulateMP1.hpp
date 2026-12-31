#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrColorModulateMP1 final : SGOComponentProperties {
  SLdrColor_MP1Typedef mColorA;
  SLdrColor_MP1Typedef mColorB;
  CMayaSpline x28_;
  CMayaSpline x60_;
  float x98_;
  float x9c_;
  ELdrBlend_Mode_MP1Enum mBlend_Mode;
  float mTimeA2B;
  float mTimeB2A;
  bool mDoReverse;
  bool mResetTargetWhenDone;
  bool mDepthCompare;
  bool mDepthUpdate;
  bool mDepthBackwards;
  bool xb1_;
  bool xb2_;
  bool xb3_;
  bool xb4_;
  bool xb5_;

  SLdrColorModulateMP1();
  SLdrColorModulateMP1(SLdrColorModulateMP1&& other) = default;
  ~SLdrColorModulateMP1() override;
  SLdrColorModulateMP1& operator=(SLdrColorModulateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrColorModulateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrColorModulateMP1& from, SLdrColorModulateMP1& to);
  static SLdrColorModulateMP1 MakeCopy(const SLdrColorModulateMP1& from);
};
CHECK_SIZEOF(SLdrColorModulateMP1, 0xb8);
