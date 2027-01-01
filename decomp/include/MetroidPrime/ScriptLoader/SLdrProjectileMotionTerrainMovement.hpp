#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIProjectileMotion.hpp"
#include "MetroidPrime/ScriptLoader/SLdrProjectileMotionCommonData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTerrainAlignmentData.hpp"

class CProjectileMotionTerrainMovement;

struct SLdrProjectileMotionTerrainMovement final : SLdrIProjectileMotion {
  SLdrProjectileMotionCommonData mProjectileMotionCommonData;
  SLdrTerrainAlignmentData mTerrainAlignmentData;
  float mSpeed;
  bool mEndWithoutGround;
  bool mCrashWithoutGround;
  bool mFollowRotation;
  bool x2f_;
  bool mSnapToGround;

  SLdrProjectileMotionTerrainMovement();
  SLdrProjectileMotionTerrainMovement(SLdrProjectileMotionTerrainMovement&& other) = default;
  ~SLdrProjectileMotionTerrainMovement() override;
  SLdrProjectileMotionTerrainMovement& operator=(SLdrProjectileMotionTerrainMovement&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IProjectileMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIProjectileMotion >& self) const override;
  rstl::auto_ptr< CProjectileMotionTerrainMovement > BuildTypedef(const rstl::rc_ptr< SLdrProjectileMotionTerrainMovement >& self) const;

  static void Load(SLdrProjectileMotionTerrainMovement& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrProjectileMotionTerrainMovement& from, SLdrProjectileMotionTerrainMovement& to);
  static SLdrProjectileMotionTerrainMovement MakeCopy(const SLdrProjectileMotionTerrainMovement& from);
};
CHECK_SIZEOF(SLdrProjectileMotionTerrainMovement, 0x38);
