#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonTouchData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"

struct SLdrTriggerInhabitant final : SGOComponentProperties {
  SLdrCommonTouchData mCommonTouchData;
  TSLdrVector< rstl::rc_ptr< SLdrIPrimitiveShapeData > > xd8_;
  CDataEnumValue x100_;
  bool x104_;

  SLdrTriggerInhabitant();
  SLdrTriggerInhabitant(SLdrTriggerInhabitant&& other) = default;
  ~SLdrTriggerInhabitant() override;
  SLdrTriggerInhabitant& operator=(SLdrTriggerInhabitant&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTriggerInhabitant& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTriggerInhabitant& from, SLdrTriggerInhabitant& to);
  static SLdrTriggerInhabitant MakeCopy(const SLdrTriggerInhabitant& from);
};
CHECK_SIZEOF(SLdrTriggerInhabitant, 0x108);
