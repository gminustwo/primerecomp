#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrMaterialDataOverride final {
  CObjectId x0_;
  CColor4f x10_;
  CObjectId x20_;
  ELdrMaterialDataOverrideType mMaterialDataOverrideType;
  ELdrMaterialDataOverrideTexture2DChoice mMaterialDataOverrideTexture2DChoice;
  uint x38_;
  ELdrMaterialDataOverrideColorChoice mMaterialDataOverrideColorChoice;
  ELdrMaterialDataOverrideTextureCubeChoice mMaterialDataOverrideTextureCubeChoice;

  SLdrMaterialDataOverride();
  SLdrMaterialDataOverride(SLdrMaterialDataOverride&& other) = default;
  ~SLdrMaterialDataOverride();
  SLdrMaterialDataOverride& operator=(SLdrMaterialDataOverride&& other) = default;

  static void Load(SLdrMaterialDataOverride& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMaterialDataOverride& from, SLdrMaterialDataOverride& to);
  static SLdrMaterialDataOverride MakeCopy(const SLdrMaterialDataOverride& from);
};
CHECK_SIZEOF(SLdrMaterialDataOverride, 0x44);
