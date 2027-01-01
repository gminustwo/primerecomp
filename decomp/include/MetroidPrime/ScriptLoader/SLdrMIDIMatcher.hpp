#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMIDIMatcher final : SGOComponentProperties {
  CMayaSpline mSpline;
  int x40_;
  uint x44_;
  float x48_;
  uint x4c_;
  float x50_;
  uint x54_;
  float x58_;
  ELdrSequenceRhythm mSequenceRhythm;
  uint x60_;
  float x64_;
  uint x68_;
  bool x6c_;

  SLdrMIDIMatcher();
  SLdrMIDIMatcher(SLdrMIDIMatcher&& other) = default;
  ~SLdrMIDIMatcher() override;
  SLdrMIDIMatcher& operator=(SLdrMIDIMatcher&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMIDIMatcher& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMIDIMatcher& from, SLdrMIDIMatcher& to);
  static SLdrMIDIMatcher MakeCopy(const SLdrMIDIMatcher& from);
};
CHECK_SIZEOF(SLdrMIDIMatcher, 0x70);
