#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonPositioningData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICreaturePositionLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"

class CCreaturePositionLogic_Circle;

struct SLdrCreaturePositionLogic_Circle final : SLdrICreaturePositionLogic {
  SLdrCommonPositioningData mCommonPositioningData;
  SLdrMinMaxDouble mMoveTime;
  SLdrMinMaxDouble mPauseTime;
  SLdrMinMaxDouble mFlipDirectionTime;
  float mMinDistance;
  float mMaxDistance;
  float mAnchorMinDistance;
  float mAnchorMaxDistance;
  float mArrivalDistance;
  bool mFaceTarget;
  bool x39_;
  bool mFlipAtObstacles;
  bool mStopAtWaypoints;
  bool mFlipDirection;

  SLdrCreaturePositionLogic_Circle();
  SLdrCreaturePositionLogic_Circle(SLdrCreaturePositionLogic_Circle&& other) = default;
  ~SLdrCreaturePositionLogic_Circle() override;
  SLdrCreaturePositionLogic_Circle& operator=(SLdrCreaturePositionLogic_Circle&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICreaturePositionLogic > BuildTypedefInterface(const rstl::rc_ptr< SLdrICreaturePositionLogic >& self) const override;
  rstl::auto_ptr< CCreaturePositionLogic_Circle > BuildTypedef(const rstl::rc_ptr< SLdrCreaturePositionLogic_Circle >& self) const;

  static void Load(SLdrCreaturePositionLogic_Circle& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrCreaturePositionLogic_Circle& from, SLdrCreaturePositionLogic_Circle& to);
  static SLdrCreaturePositionLogic_Circle MakeCopy(const SLdrCreaturePositionLogic_Circle& from);
};
CHECK_SIZEOF(SLdrCreaturePositionLogic_Circle, 0x40);
