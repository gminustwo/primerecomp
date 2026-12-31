#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionFilters.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITargetSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTargetingFilters.hpp"

class CTargetSelectorLineOfSight;

struct SLdrTargetSelectorLineOfSight final : SLdrITargetSelector {
  SLdrCollisionFilters mIncludeFilters;
  SLdrCollisionFilters mExcludeFilters;
  CVector3f mOffset;
  rstl::string mJointName;
  CMayaSpline mHalfWidth;
  CMayaSpline mHalfHeight;
  SLdrTargetingFilters mTargetingFilters;
  float mRange;
  float mExtraRangeForTarget;
  bool mCheckObstruction;
  bool mFromPlayer;
  bool mCheckRangeOnly;
  bool mBackward;

  SLdrTargetSelectorLineOfSight();
  SLdrTargetSelectorLineOfSight(SLdrTargetSelectorLineOfSight&& other) = default;
  ~SLdrTargetSelectorLineOfSight() override;
  SLdrTargetSelectorLineOfSight& operator=(SLdrTargetSelectorLineOfSight&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITargetSelector > BuildTypedefInterface(const rstl::rc_ptr< SLdrITargetSelector >& self) const override;
  rstl::auto_ptr< CTargetSelectorLineOfSight > BuildTypedef(const rstl::rc_ptr< SLdrTargetSelectorLineOfSight >& self) const;

  static void Load(SLdrTargetSelectorLineOfSight& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrTargetSelectorLineOfSight& from, SLdrTargetSelectorLineOfSight& to);
  static SLdrTargetSelectorLineOfSight MakeCopy(const SLdrTargetSelectorLineOfSight& from);
};
CHECK_SIZEOF(SLdrTargetSelectorLineOfSight, 0xd8);
