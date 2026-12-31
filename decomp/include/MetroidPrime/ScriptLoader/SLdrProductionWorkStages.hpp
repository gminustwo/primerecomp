#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrProductionWorkStages final {
  CDataEnumValue x0_;
  CDataEnumValue x4_;
  CDataEnumValue x8_;
  CDataEnumValue xc_;
  CDataEnumValue x10_;
  ELdrProductionWorkStageEnum mProductionWorkStageEnum;

  SLdrProductionWorkStages();
  SLdrProductionWorkStages(SLdrProductionWorkStages&& other) = default;
  ~SLdrProductionWorkStages();
  SLdrProductionWorkStages& operator=(SLdrProductionWorkStages&& other) = default;

  static void Load(SLdrProductionWorkStages& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProductionWorkStages& from, SLdrProductionWorkStages& to);
  static SLdrProductionWorkStages MakeCopy(const SLdrProductionWorkStages& from);
};
CHECK_SIZEOF(SLdrProductionWorkStages, 0x18);
