#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTrigger_MP1Typedef.hpp"

struct SLdrSteamMP1 final : SGOComponentProperties {
  SLdrTrigger_MP1Typedef mTrigger;
  CColor4f x40_;
  CObjectId x50_;
  CMayaSpline x60_;
  CMayaSpline x98_;
  CObjectId xd0_;
  float xe0_;
  float xe4_;
  float xe8_;
  float xec_;
  float xf0_;
  float xf4_;
  float xf8_;
  float xfc_;
  float x100_;
  bool x104_;
  bool x105_;

  SLdrSteamMP1();
  SLdrSteamMP1(SLdrSteamMP1&& other) = default;
  ~SLdrSteamMP1() override;
  SLdrSteamMP1& operator=(SLdrSteamMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSteamMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSteamMP1& from, SLdrSteamMP1& to);
  static SLdrSteamMP1 MakeCopy(const SLdrSteamMP1& from);
};
CHECK_SIZEOF(SLdrSteamMP1, 0x108);
