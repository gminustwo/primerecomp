#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CVerticalLeadPositionBehaviorData;

struct SLdrVerticalLeadPositionBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mSpline;
  float mNeutralPosition;
  float mNeutralAngle;
  bool mFollowGround;
  bool mSkipLandingFrame;
  bool mFollowRise;
  bool mReturnToNeutral;

  SLdrVerticalLeadPositionBehaviorData();
  SLdrVerticalLeadPositionBehaviorData(SLdrVerticalLeadPositionBehaviorData&& other) = default;
  ~SLdrVerticalLeadPositionBehaviorData() override;
  SLdrVerticalLeadPositionBehaviorData& operator=(SLdrVerticalLeadPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CVerticalLeadPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrVerticalLeadPositionBehaviorData >& self) const;

  static void Load(SLdrVerticalLeadPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrVerticalLeadPositionBehaviorData& from, SLdrVerticalLeadPositionBehaviorData& to);
  static SLdrVerticalLeadPositionBehaviorData MakeCopy(const SLdrVerticalLeadPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrVerticalLeadPositionBehaviorData, 0x50);
