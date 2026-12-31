#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrContactDamage_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVector_MP1Typedef.hpp"

struct SLdrPhazonPoolMP1 final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CObjectId x28_;
  CObjectId x38_;
  SLdrVector_MP1Typedef mOrientedForce;
  SLdrContactDamage_MP1Typedef mContactDamage;
  uint x7c_;
  int mTriggerFlags;
  float x84_;
  float x88_;
  float x8c_;
  float x90_;
  bool x94_;

  SLdrPhazonPoolMP1();
  SLdrPhazonPoolMP1(SLdrPhazonPoolMP1&& other) = default;
  ~SLdrPhazonPoolMP1() override;
  SLdrPhazonPoolMP1& operator=(SLdrPhazonPoolMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrPhazonPoolMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhazonPoolMP1& from, SLdrPhazonPoolMP1& to);
  static SLdrPhazonPoolMP1 MakeCopy(const SLdrPhazonPoolMP1& from);
};
CHECK_SIZEOF(SLdrPhazonPoolMP1, 0x98);
