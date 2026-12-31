#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrSilhouetteShellMaterialLooseData final {
  CObjectId x0_;
  CObjectId x10_;
  CObjectId x20_;

  SLdrSilhouetteShellMaterialLooseData();
  SLdrSilhouetteShellMaterialLooseData(SLdrSilhouetteShellMaterialLooseData&& other) = default;
  ~SLdrSilhouetteShellMaterialLooseData();
  SLdrSilhouetteShellMaterialLooseData& operator=(SLdrSilhouetteShellMaterialLooseData&& other) = default;

  static void Load(SLdrSilhouetteShellMaterialLooseData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrSilhouetteShellMaterialLooseData& from, SLdrSilhouetteShellMaterialLooseData& to);
  static SLdrSilhouetteShellMaterialLooseData MakeCopy(const SLdrSilhouetteShellMaterialLooseData& from);
};
CHECK_SIZEOF(SLdrSilhouetteShellMaterialLooseData, 0x30);
