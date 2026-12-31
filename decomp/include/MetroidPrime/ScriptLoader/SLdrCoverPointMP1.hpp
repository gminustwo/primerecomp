#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCoverPointMP1 final : SGOComponentProperties {
  int mFlags;
  float mHorizontalAngle;
  float mVerticalAngle;
  float mCoverTime;
  bool mCrouch;

  SLdrCoverPointMP1();
  SLdrCoverPointMP1(SLdrCoverPointMP1&& other) = default;
  ~SLdrCoverPointMP1() override;
  SLdrCoverPointMP1& operator=(SLdrCoverPointMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCoverPointMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCoverPointMP1& from, SLdrCoverPointMP1& to);
  static SLdrCoverPointMP1 MakeCopy(const SLdrCoverPointMP1& from);
};
CHECK_SIZEOF(SLdrCoverPointMP1, 0x20);
