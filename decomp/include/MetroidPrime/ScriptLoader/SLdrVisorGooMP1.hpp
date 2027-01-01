#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColor_MP1Typedef.hpp"

struct SLdrVisorGooMP1 final : SGOComponentProperties {
  CObjectId mParticle;
  CObjectId mElectric;
  SLdrColor_MP1Typedef mColor;
  CObjectId mSfx;
  float mMinRange;
  float mMaxRange;
  float mChanceMinRange;
  float mChanceMaxRange;
  bool mNoViewCheck;

  SLdrVisorGooMP1();
  SLdrVisorGooMP1(SLdrVisorGooMP1&& other) = default;
  ~SLdrVisorGooMP1() override;
  SLdrVisorGooMP1& operator=(SLdrVisorGooMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrVisorGooMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVisorGooMP1& from, SLdrVisorGooMP1& to);
  static SLdrVisorGooMP1 MakeCopy(const SLdrVisorGooMP1& from);
};
CHECK_SIZEOF(SLdrVisorGooMP1, 0x60);
