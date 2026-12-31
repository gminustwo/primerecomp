#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrRelayConditionalTest final {
  CDataEnumValue mPlayerItem;
  CGuid mEnvironmentVar1;
  CGuid mEnvironmentVar2;
  ELdrRelayConditional_BooleanTest mRelayConditional_BooleanTest;
  ELdrRelayConditional_Input mInput1;
  ELdrRelayConditional_ArithmeticTest mRelayConditional_ArithmeticTest;
  ELdrRelayConditional_Input mInput2;
  int mAmount;
  ELdrRelayConditional_ProductionFlags mRelayConditional_ProductionFlags;

  SLdrRelayConditionalTest();
  SLdrRelayConditionalTest(SLdrRelayConditionalTest&& other) = default;
  ~SLdrRelayConditionalTest();
  SLdrRelayConditionalTest& operator=(SLdrRelayConditionalTest&& other) = default;

  static void Load(SLdrRelayConditionalTest& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrRelayConditionalTest& from, SLdrRelayConditionalTest& to);
  static SLdrRelayConditionalTest MakeCopy(const SLdrRelayConditionalTest& from);
};
CHECK_SIZEOF(SLdrRelayConditionalTest, 0x3c);
