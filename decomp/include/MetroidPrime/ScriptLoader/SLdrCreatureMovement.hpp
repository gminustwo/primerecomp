#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrainAlignmentData.hpp"

struct SLdrCreatureMovement final : SGOComponentProperties {
  SLdrTerrainAlignmentData mTerrainAlignmentData;
  ELdrMovementContext mMovementContext;
  ELdrMovementDirection mMovementDirection;
  ELdrAlignmentMode mAlignmentMode;
  bool x2c_;
  bool x2d_;
  bool x2e_;

  SLdrCreatureMovement();
  SLdrCreatureMovement(SLdrCreatureMovement&& other) = default;
  ~SLdrCreatureMovement() override;
  SLdrCreatureMovement& operator=(SLdrCreatureMovement&& other) = default;

  void Load(CInputStream& in, CScriptLoadContext& context) override;

  static void Load(SLdrCreatureMovement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreatureMovement& from, SLdrCreatureMovement& to);
  static SLdrCreatureMovement MakeCopy(const SLdrCreatureMovement& from);
};
CHECK_SIZEOF(SLdrCreatureMovement, 0x30);
