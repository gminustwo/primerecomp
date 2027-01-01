#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrTouchLooseData final {
  CDataEnumBitField x0_;
  CDataEnumValue x68_;
  CDataEnumValue x6c_;
  CDataEnumValue x70_;
  CDataEnumValue x74_;
  CDataEnumValue x78_;
  CDataEnumValue x7c_;
  CDataEnumValue x80_;
  CDataEnumValue x84_;
  CDataEnumValue x88_;
  CDataEnumBitField x90_;

  SLdrTouchLooseData();
  SLdrTouchLooseData(SLdrTouchLooseData&& other) = default;
  ~SLdrTouchLooseData();
  SLdrTouchLooseData& operator=(SLdrTouchLooseData&& other) = default;

  static void Load(SLdrTouchLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTouchLooseData& from, SLdrTouchLooseData& to);
  static SLdrTouchLooseData MakeCopy(const SLdrTouchLooseData& from);
};
CHECK_SIZEOF(SLdrTouchLooseData, 0xf8);
