#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrTouch final : SGOComponentProperties {
  SLdrCommonTouchData mCommonTouchData;
  CDataEnumValue xd8_;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > xe0_;
  uint x108_;
  ELdrTouchBoundsSource mTouchBoundsSource;
  bool x110_;
  bool x111_;

  SLdrTouch();
  SLdrTouch(SLdrTouch&& other) = default;
  ~SLdrTouch() override;
  SLdrTouch& operator=(SLdrTouch&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTouch& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTouch& from, SLdrTouch& to);
  static SLdrTouch MakeCopy(const SLdrTouch& from);
};
CHECK_SIZEOF(SLdrTouch, 0x118);
