#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrStreamedAudioMP1 final : SGOComponentProperties {
  rstl::string mFileName;
  float mFadeIn;
  float mFadeOut;
  int mVolume;
  int x2c_;
  bool mNoStopOnDeactivate;
  bool mMusic;
  bool x32_;

  SLdrStreamedAudioMP1();
  SLdrStreamedAudioMP1(SLdrStreamedAudioMP1&& other) = default;
  ~SLdrStreamedAudioMP1() override;
  SLdrStreamedAudioMP1& operator=(SLdrStreamedAudioMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrStreamedAudioMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrStreamedAudioMP1& from, SLdrStreamedAudioMP1& to);
  static SLdrStreamedAudioMP1 MakeCopy(const SLdrStreamedAudioMP1& from);
};
CHECK_SIZEOF(SLdrStreamedAudioMP1, 0x38);
