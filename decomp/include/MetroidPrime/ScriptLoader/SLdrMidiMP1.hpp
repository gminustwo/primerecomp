#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMidiMP1 final : SGOComponentProperties {
  CObjectId mCsng;
  float mFadeIn;
  float mFadeOut;
  int mVolume;

  SLdrMidiMP1();
  SLdrMidiMP1(SLdrMidiMP1&& other) = default;
  ~SLdrMidiMP1() override;
  SLdrMidiMP1& operator=(SLdrMidiMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMidiMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMidiMP1& from, SLdrMidiMP1& to);
  static SLdrMidiMP1 MakeCopy(const SLdrMidiMP1& from);
};
CHECK_SIZEOF(SLdrMidiMP1, 0x28);
