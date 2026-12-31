#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimSet_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealth_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIceAttackWeights_MP1Typedef.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMetroidPrimeData_MP1Typedef.hpp"

struct SLdrMetroidPrimeRelayMP1 final : SGOComponentProperties {
  SLdrAnimSet_MP1Typedef mAnimSet;
  rstl::string x48_;
  SLdrHealth_MP1Typedef x60_;
  SLdrHealth_MP1Typedef x6c_;
  SLdrIceAttackWeights_MP1Typedef x78_;
  SLdrIceAttackWeights_MP1Typedef xb4_;
  SLdrIceAttackWeights_MP1Typedef xf0_;
  SLdrIceAttackWeights_MP1Typedef x12c_;
  SLdrMetroidPrimeData_MP1Typedef mMetroidPrimeData;
  int x1300_;
  float x1304_;
  float x1308_;
  float x130c_;
  uint x1310_;
  int x1314_;
  int x1318_;
  int x131c_;
  bool x1320_;

  SLdrMetroidPrimeRelayMP1();
  SLdrMetroidPrimeRelayMP1(SLdrMetroidPrimeRelayMP1&& other) = default;
  ~SLdrMetroidPrimeRelayMP1() override;
  SLdrMetroidPrimeRelayMP1& operator=(SLdrMetroidPrimeRelayMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrMetroidPrimeRelayMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMetroidPrimeRelayMP1& from, SLdrMetroidPrimeRelayMP1& to);
  static SLdrMetroidPrimeRelayMP1 MakeCopy(const SLdrMetroidPrimeRelayMP1& from);
};
CHECK_SIZEOF(SLdrMetroidPrimeRelayMP1, 0x1328);
