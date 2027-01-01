#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLocomotionModeControl.hpp"

class CCreaturePositionLogic_MoveToTarget;

struct SLdrCreaturePositionLogic_MoveToTarget final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;
  SLdrLocomotionModeControl mLocomotionModeControl;
  float mDistance;
  float mReservedRadius;
  bool mNeedsNavMeshLineOfSight;
  bool mReservePosition;
  bool mUseLocomotionModeControl;

  SLdrCreaturePositionLogic_MoveToTarget();
  SLdrCreaturePositionLogic_MoveToTarget(SLdrCreaturePositionLogic_MoveToTarget&& other) = default;
  ~SLdrCreaturePositionLogic_MoveToTarget() override;
  SLdrCreaturePositionLogic_MoveToTarget& operator=(SLdrCreaturePositionLogic_MoveToTarget&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_MoveToTarget > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_MoveToTarget >& self) const;

  static void Load(SLdrCreaturePositionLogic_MoveToTarget& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_MoveToTarget& from, SLdrCreaturePositionLogic_MoveToTarget& to);
  static SLdrCreaturePositionLogic_MoveToTarget MakeCopy(const SLdrCreaturePositionLogic_MoveToTarget& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_MoveToTarget, 0x28);
