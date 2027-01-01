#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrPlayerStateChangeMP1 final : SGOComponentProperties {
  int mItemType;
  int mItemCapacity;
  int mItemCount;
  int mControl;
  int mControlCommandOption;

  SLdrPlayerStateChangeMP1();
  SLdrPlayerStateChangeMP1(SLdrPlayerStateChangeMP1&& other) = default;
  ~SLdrPlayerStateChangeMP1() override;
  SLdrPlayerStateChangeMP1& operator=(SLdrPlayerStateChangeMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPlayerStateChangeMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPlayerStateChangeMP1& from, SLdrPlayerStateChangeMP1& to);
  static SLdrPlayerStateChangeMP1 MakeCopy(const SLdrPlayerStateChangeMP1& from);
};
CHECK_SIZEOF(SLdrPlayerStateChangeMP1, 0x20);
