#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMasterLayer_MP1Typedef.hpp"

struct SLdrSpecialFunctionMP1 final : SGOComponentProperties {
  rstl::string mLocatorName;
  CObjectId x20_;
  CObjectId x30_;
  CObjectId x40_;
  SLdrMasterLayer_MP1Typedef mMasterLayer;
  int mSpecialFunction;
  float x7c_;
  float x80_;
  float x84_;
  int mItemType;
  float x8c_;

  SLdrSpecialFunctionMP1();
  SLdrSpecialFunctionMP1(SLdrSpecialFunctionMP1&& other) = default;
  ~SLdrSpecialFunctionMP1() override;
  SLdrSpecialFunctionMP1& operator=(SLdrSpecialFunctionMP1&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrSpecialFunctionMP1& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSpecialFunctionMP1& from, SLdrSpecialFunctionMP1& to);
  static SLdrSpecialFunctionMP1 MakeCopy(const SLdrSpecialFunctionMP1& from);
};
CHECK_SIZEOF(SLdrSpecialFunctionMP1, 0x90);
