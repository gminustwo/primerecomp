#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrActorRotateMP1 final : SGOComponentProperties {
  SLdrVector_MP1Typedef mRotation;
  float mMaxTime;
  bool mUpdateOnCreation;
  bool mUpdateActors;
  bool x1a_;

  SLdrActorRotateMP1();
  SLdrActorRotateMP1(SLdrActorRotateMP1&& other) = default;
  ~SLdrActorRotateMP1() override;
  SLdrActorRotateMP1& operator=(SLdrActorRotateMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrActorRotateMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrActorRotateMP1& from, SLdrActorRotateMP1& to);
  static SLdrActorRotateMP1 MakeCopy(const SLdrActorRotateMP1& from);
};
CHECK_SIZEOF(SLdrActorRotateMP1, 0x20);
