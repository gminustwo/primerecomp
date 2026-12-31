#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrTouchableTrigger final : SGOComponentProperties {
  SLdrCommonTouchData mCommonTouchData;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > xd8_;
  CVector3f x100_;
  CDataEnumValue x10c_;
  bool x110_;
  bool x111_;
  bool x112_;

  SLdrTouchableTrigger();
  SLdrTouchableTrigger(SLdrTouchableTrigger&& other) = default;
  ~SLdrTouchableTrigger() override;
  SLdrTouchableTrigger& operator=(SLdrTouchableTrigger&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTouchableTrigger& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTouchableTrigger& from, SLdrTouchableTrigger& to);
  static SLdrTouchableTrigger MakeCopy(const SLdrTouchableTrigger& from);
};
CHECK_SIZEOF(SLdrTouchableTrigger, 0x118);
