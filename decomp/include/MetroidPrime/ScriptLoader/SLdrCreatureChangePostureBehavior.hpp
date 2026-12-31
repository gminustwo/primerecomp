#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrCreatureChangePostureBehavior final : SGOComponentProperties {
  ELdrPosture mPosture;
  float xc_;
  float x10_;
  bool x14_;
  bool x15_;
  bool x16_;

  SLdrCreatureChangePostureBehavior();
  SLdrCreatureChangePostureBehavior(SLdrCreatureChangePostureBehavior&& other) = default;
  ~SLdrCreatureChangePostureBehavior() override;
  SLdrCreatureChangePostureBehavior& operator=(SLdrCreatureChangePostureBehavior&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureChangePostureBehavior& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureChangePostureBehavior& from, SLdrCreatureChangePostureBehavior& to);
  static SLdrCreatureChangePostureBehavior MakeCopy(const SLdrCreatureChangePostureBehavior& from);
};
CHECK_SIZEOF(SLdrCreatureChangePostureBehavior, 0x18);
