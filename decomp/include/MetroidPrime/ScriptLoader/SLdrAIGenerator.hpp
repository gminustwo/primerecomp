#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGenerateDeleterOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

struct SLdrAIGenerator final : SGOComponentProperties {
  SLdrMinMaxDouble mMinMaxDouble;
  TSLdrVector< rstl::string > x10_;
  rstl::string x38_;
  rstl::string x50_;
  TSLdrVector< rstl::string > x68_;
  SLdrGenerateDeleterOptions mGenerateDeleterOptions;
  CDataEnumValue x98_;
  int x9c_;
  int xa0_;
  uint xa4_;
  float xa8_;
  float xac_;
  float xb0_;
  float xb4_;
  float xb8_;
  ELdrAIGeneratorSelectionMethod mAIGeneratorSelectionMethod;
  float xc0_;
  float xc4_;
  float xc8_;
  bool xcc_;
  bool xcd_;
  bool xce_;
  bool xcf_;
  bool xd0_;
  bool xd1_;
  bool xd2_;
  bool xd3_;
  bool xd4_;
  bool xd5_;

  SLdrAIGenerator();
  SLdrAIGenerator(SLdrAIGenerator&& other) = default;
  ~SLdrAIGenerator() override;
  SLdrAIGenerator& operator=(SLdrAIGenerator&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAIGenerator& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAIGenerator& from, SLdrAIGenerator& to);
  static SLdrAIGenerator MakeCopy(const SLdrAIGenerator& from);
};
CHECK_SIZEOF(SLdrAIGenerator, 0xd8);
