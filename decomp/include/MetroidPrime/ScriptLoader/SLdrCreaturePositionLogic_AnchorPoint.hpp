#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"

class CCreaturePositionLogic_AnchorPoint;

struct SLdrCreaturePositionLogic_AnchorPoint final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;
  CVector3f mLineOfSightOffset;
  float mMaxTimeWithoutLineOfSight;
  bool mMoveWithAnchor;

  SLdrCreaturePositionLogic_AnchorPoint();
  SLdrCreaturePositionLogic_AnchorPoint(SLdrCreaturePositionLogic_AnchorPoint&& other) = default;
  ~SLdrCreaturePositionLogic_AnchorPoint() override;
  SLdrCreaturePositionLogic_AnchorPoint& operator=(SLdrCreaturePositionLogic_AnchorPoint&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_AnchorPoint > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_AnchorPoint >& self) const;

  static void Load(SLdrCreaturePositionLogic_AnchorPoint& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_AnchorPoint& from, SLdrCreaturePositionLogic_AnchorPoint& to);
  static SLdrCreaturePositionLogic_AnchorPoint MakeCopy(const SLdrCreaturePositionLogic_AnchorPoint& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_AnchorPoint, 0x20);
