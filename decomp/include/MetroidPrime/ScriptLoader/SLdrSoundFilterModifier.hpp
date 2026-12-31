#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSoundFilterModifier final : SGOComponentProperties {
  CMayaSpline x8_;
  rstl::string x40_;
  CMayaSpline x58_;
  bool x90_;
  bool x91_;

  SLdrSoundFilterModifier();
  SLdrSoundFilterModifier(SLdrSoundFilterModifier&& other) = default;
  ~SLdrSoundFilterModifier() override;
  SLdrSoundFilterModifier& operator=(SLdrSoundFilterModifier&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSoundFilterModifier& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSoundFilterModifier& from, SLdrSoundFilterModifier& to);
  static SLdrSoundFilterModifier MakeCopy(const SLdrSoundFilterModifier& from);
};
CHECK_SIZEOF(SLdrSoundFilterModifier, 0x98);
