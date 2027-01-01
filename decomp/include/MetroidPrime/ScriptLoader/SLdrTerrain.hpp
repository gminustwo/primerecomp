#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrainClutterSet.hpp"

struct SLdrTerrain final : SGOComponentProperties {
  CObjectId x8_;
  CObjectId x18_;
  CObjectId x28_;
  CObjectId x38_;
  CObjectId x48_;
  CObjectId x58_;
  CObjectId x68_;
  SLdrModelLightingData mModelLightingData;
  TSLdrVector< SLdrTerrainClutterSet > x90_;
  float xb8_;
  float xbc_;
  ELdrTerrainLODMeshExtent xc0_;
  ELdrTerrainLODMeshExtent xc4_;
  uint xc8_;
  uint xcc_;
  uint xd0_;
  uint xd4_;

  SLdrTerrain();
  SLdrTerrain(SLdrTerrain&& other) = default;
  ~SLdrTerrain() override;
  SLdrTerrain& operator=(SLdrTerrain&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrTerrain& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTerrain& from, SLdrTerrain& to);
  static SLdrTerrain MakeCopy(const SLdrTerrain& from);
};
CHECK_SIZEOF(SLdrTerrain, 0xd8);
