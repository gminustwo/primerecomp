#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"

class CProjectileMotionWaypointFollower;

struct SLdrProjectileMotionWaypointFollower final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  CMayaSpline mSpline;
  ELdrSplineType mSplineType;

  SLdrProjectileMotionWaypointFollower();
  SLdrProjectileMotionWaypointFollower(SLdrProjectileMotionWaypointFollower&& other) = default;
  ~SLdrProjectileMotionWaypointFollower() override;
  SLdrProjectileMotionWaypointFollower& operator=(SLdrProjectileMotionWaypointFollower&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionWaypointFollower > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionWaypointFollower >& self) const;

  static void Load(SLdrProjectileMotionWaypointFollower& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionWaypointFollower& from, SLdrProjectileMotionWaypointFollower& to);
  static SLdrProjectileMotionWaypointFollower MakeCopy(const SLdrProjectileMotionWaypointFollower& from);
};
CHECK_SIZEOF(SLdrProjectileMotionWaypointFollower, 0x50);
