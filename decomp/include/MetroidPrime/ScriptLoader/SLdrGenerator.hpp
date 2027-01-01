#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenerateDeleterOptions.hpp"

struct SLdrGenerator final : SGOComponentProperties {
  CVector3f x8_;
  CVector3f x14_;
  SLdrGenerateDeleterOptions mGenerateDeleterOptions;
  int x28_;
  int x2c_;
  int x30_;
  ELdrGeneratorLocations mGeneratorLocations;
  ELdrGeneratorRotationOverride mGeneratorRotationOverride;
  float x3c_;
  float x40_;
  bool x44_;
  bool x45_;
  bool x46_;
  bool x47_;
  bool x48_;
  bool x49_;
  bool x4a_;
  bool x4b_;
  bool x4c_;
  bool x4d_;
  bool x4e_;
  bool x4f_;
  bool x50_;

  SLdrGenerator();
  SLdrGenerator(SLdrGenerator&& other) = default;
  ~SLdrGenerator() override;
  SLdrGenerator& operator=(SLdrGenerator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrGenerator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrGenerator& from, SLdrGenerator& to);
  static SLdrGenerator MakeCopy(const SLdrGenerator& from);
};
CHECK_SIZEOF(SLdrGenerator, 0x58);
