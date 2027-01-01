#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrICameraBehaviorData.hpp"

class CFrameGroundPositionBehaviorData;

struct SLdrFrameGroundPositionBehaviorData final : SLdrICameraBehaviorData {
  float mHeightAboveGround;
  float mDepthBelowGround;
  ELdrFrameGroundPathCompareObject mFrameGroundPathCompareObject;
  bool mIgnorePathLimits;

  SLdrFrameGroundPositionBehaviorData();
  SLdrFrameGroundPositionBehaviorData(SLdrFrameGroundPositionBehaviorData&& other) = default;
  ~SLdrFrameGroundPositionBehaviorData() override;
  SLdrFrameGroundPositionBehaviorData& operator=(SLdrFrameGroundPositionBehaviorData&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ICameraBehaviorData > BuildTypedefInterface(const rstl::rc_ptr< SLdrICameraBehaviorData >& self) const override;
  rstl::auto_ptr< CFrameGroundPositionBehaviorData > BuildTypedef(const rstl::rc_ptr< SLdrFrameGroundPositionBehaviorData >& self) const;

  static void Load(SLdrFrameGroundPositionBehaviorData& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrFrameGroundPositionBehaviorData& from, SLdrFrameGroundPositionBehaviorData& to);
  static SLdrFrameGroundPositionBehaviorData MakeCopy(const SLdrFrameGroundPositionBehaviorData& from);
};
CHECK_SIZEOF(SLdrFrameGroundPositionBehaviorData, 0x18);
