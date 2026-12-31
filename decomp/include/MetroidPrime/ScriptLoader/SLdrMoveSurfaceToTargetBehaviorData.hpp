#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrConvergence.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CMoveSurfaceToTargetBehaviorData;

struct SLdrMoveSurfaceToTargetBehaviorData final : SLdrICameraBehaviorData {
  SLdrConvergence mMoveConvergence;
  SLdrConvergence mTurnConvergence;
  bool mMove;
  bool mTurn;

  SLdrMoveSurfaceToTargetBehaviorData();
  SLdrMoveSurfaceToTargetBehaviorData(SLdrMoveSurfaceToTargetBehaviorData&& other) = default;
  ~SLdrMoveSurfaceToTargetBehaviorData() override;
  SLdrMoveSurfaceToTargetBehaviorData& operator=(SLdrMoveSurfaceToTargetBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CMoveSurfaceToTargetBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrMoveSurfaceToTargetBehaviorData >& self) const;

  static void Load(SLdrMoveSurfaceToTargetBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrMoveSurfaceToTargetBehaviorData& from, SLdrMoveSurfaceToTargetBehaviorData& to);
  static SLdrMoveSurfaceToTargetBehaviorData MakeCopy(const SLdrMoveSurfaceToTargetBehaviorData& from);
};
CHECK_SIZEOF(SLdrMoveSurfaceToTargetBehaviorData, 0x70);
