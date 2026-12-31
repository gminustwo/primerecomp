#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFootprintFadeOutData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrFootprintRenderData.hpp"

struct SLdrFootprintData final {
  SLdrFootprintRenderData mFootprintRenderData;
  SLdrFootprintFadeOutData mFootprintFadeOutData;
  ELdrMaterialTypeEnum mMaterialTypeEnum;

  SLdrFootprintData();
  SLdrFootprintData(SLdrFootprintData&& other) = default;
  ~SLdrFootprintData();
  SLdrFootprintData& operator=(SLdrFootprintData&& other) = default;

  static void Load(SLdrFootprintData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFootprintData& from, SLdrFootprintData& to);
  static SLdrFootprintData MakeCopy(const SLdrFootprintData& from);
};
CHECK_SIZEOF(SLdrFootprintData, 0x64);
