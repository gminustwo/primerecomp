#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCommonAimTargetingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIAimTargeting.hpp"

class CAimTargetingMultiTargetCentroid;

struct SLdrAimTargetingMultiTargetCentroid final : SLdrIAimTargeting {
  SLdrCommonAimTargetingData mCommonAimTargetingData;
  float mPullBackDistance;
  float mMaxHeightDifference;
  float mRadius;

  SLdrAimTargetingMultiTargetCentroid();
  SLdrAimTargetingMultiTargetCentroid(SLdrAimTargetingMultiTargetCentroid&& other) = default;
  ~SLdrAimTargetingMultiTargetCentroid() override;
  SLdrAimTargetingMultiTargetCentroid& operator=(SLdrAimTargetingMultiTargetCentroid&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IAimTargeting > BuildTypedefInterface(const rstl::rc_ptr< SLdrIAimTargeting >& self) const override;
  rstl::auto_ptr< CAimTargetingMultiTargetCentroid > BuildTypedef(const rstl::rc_ptr< SLdrAimTargetingMultiTargetCentroid >& self) const;

  static void Load(SLdrAimTargetingMultiTargetCentroid& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrAimTargetingMultiTargetCentroid& from, SLdrAimTargetingMultiTargetCentroid& to);
  static SLdrAimTargetingMultiTargetCentroid MakeCopy(const SLdrAimTargetingMultiTargetCentroid& from);
};
CHECK_SIZEOF(SLdrAimTargetingMultiTargetCentroid, 0x18);
