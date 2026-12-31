#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"

struct SLdrAiTargetManager final : SGOComponentProperties {
  CDataEnumValue mPlayerType;
  CDataEnumBitField mAiTypes;
  CDataEnumBitField mProjectileTypes;

  SLdrAiTargetManager();
  SLdrAiTargetManager(SLdrAiTargetManager&& other) = default;
  ~SLdrAiTargetManager() override;
  SLdrAiTargetManager& operator=(SLdrAiTargetManager&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrAiTargetManager& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAiTargetManager& from, SLdrAiTargetManager& to);
  static SLdrAiTargetManager MakeCopy(const SLdrAiTargetManager& from);
};
CHECK_SIZEOF(SLdrAiTargetManager, 0xe0);
