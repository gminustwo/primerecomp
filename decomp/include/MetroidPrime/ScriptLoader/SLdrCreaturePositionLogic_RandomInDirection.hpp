#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLocomotionModeControl.hpp"

class CCreaturePositionLogic_RandomInDirection;

struct SLdrCreaturePositionLogic_RandomInDirection final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;
  CVector3f mLineOfSightOffset;
  SLdrLocomotionModeControl mLocomotionModeControl;
  CVector3f mDirection;
  float mMinDistance;
  float mMaxDistance;
  float mMaxTimeWithoutLineOfSight;
  float mReservedRadius;
  bool mNeedsNavMeshLineOfSight;
  bool mStayInDirection;
  bool mDirectionalLocomotion;
  bool mReservePosition;

  SLdrCreaturePositionLogic_RandomInDirection();
  SLdrCreaturePositionLogic_RandomInDirection(SLdrCreaturePositionLogic_RandomInDirection&& other) = default;
  ~SLdrCreaturePositionLogic_RandomInDirection() override;
  SLdrCreaturePositionLogic_RandomInDirection& operator=(SLdrCreaturePositionLogic_RandomInDirection&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_RandomInDirection > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_RandomInDirection >& self) const;

  static void Load(SLdrCreaturePositionLogic_RandomInDirection& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_RandomInDirection& from, SLdrCreaturePositionLogic_RandomInDirection& to);
  static SLdrCreaturePositionLogic_RandomInDirection MakeCopy(const SLdrCreaturePositionLogic_RandomInDirection& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_RandomInDirection, 0x48);
