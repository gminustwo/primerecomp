#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAttackManagerTest final : SGOComponentProperties {
  CDataEnumValue x8_;

  SLdrAttackManagerTest();
  SLdrAttackManagerTest(SLdrAttackManagerTest&& other) = default;
  ~SLdrAttackManagerTest() override;
  SLdrAttackManagerTest& operator=(SLdrAttackManagerTest&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAttackManagerTest& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAttackManagerTest& from, SLdrAttackManagerTest& to);
  static SLdrAttackManagerTest MakeCopy(const SLdrAttackManagerTest& from);
};
CHECK_SIZEOF(SLdrAttackManagerTest, 0x10);
