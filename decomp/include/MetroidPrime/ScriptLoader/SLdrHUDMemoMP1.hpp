#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrHUDMemoMP1 final : SGOComponentProperties {
  CObjectId mMessage;
  float mDisplayTime;
  int mDisplayType;
  uint x20_;
  bool mClearMemoWindow;

  SLdrHUDMemoMP1();
  SLdrHUDMemoMP1(SLdrHUDMemoMP1&& other) = default;
  ~SLdrHUDMemoMP1() override;
  SLdrHUDMemoMP1& operator=(SLdrHUDMemoMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrHUDMemoMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHUDMemoMP1& from, SLdrHUDMemoMP1& to);
  static SLdrHUDMemoMP1 MakeCopy(const SLdrHUDMemoMP1& from);
};
CHECK_SIZEOF(SLdrHUDMemoMP1, 0x28);
