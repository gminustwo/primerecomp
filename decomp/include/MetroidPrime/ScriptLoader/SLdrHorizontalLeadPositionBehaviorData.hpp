#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CHorizontalLeadPositionBehaviorData;

struct SLdrHorizontalLeadPositionBehaviorData final : SLdrICameraBehaviorData {
  CMayaSpline mSpline;
  float mNeutralPosition;
  float mNeutralAngle;
  bool mReturnToNeutral;
  bool mReturnOnlyOnGround;

  SLdrHorizontalLeadPositionBehaviorData();
  SLdrHorizontalLeadPositionBehaviorData(SLdrHorizontalLeadPositionBehaviorData&& other) = default;
  ~SLdrHorizontalLeadPositionBehaviorData() override;
  SLdrHorizontalLeadPositionBehaviorData& operator=(SLdrHorizontalLeadPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CHorizontalLeadPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrHorizontalLeadPositionBehaviorData >& self) const;

  static void Load(SLdrHorizontalLeadPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrHorizontalLeadPositionBehaviorData& from, SLdrHorizontalLeadPositionBehaviorData& to);
  static SLdrHorizontalLeadPositionBehaviorData MakeCopy(const SLdrHorizontalLeadPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrHorizontalLeadPositionBehaviorData, 0x50);
