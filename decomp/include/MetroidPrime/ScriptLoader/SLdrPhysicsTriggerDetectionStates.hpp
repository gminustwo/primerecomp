#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrITriggerDetectionStates.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhysicsLandedThisFrameData.hpp"

class CPhysicsTriggerDetectionStates;

struct SLdrPhysicsTriggerDetectionStates final : SLdrITriggerDetectionStates {
  SLdrPhysicsLandedThisFrameData mPhysicsLandedThisFrameData;
  bool mOnGround;
  bool mOffGround;
  bool mLandedThisFrame;
  bool mMoving;

  SLdrPhysicsTriggerDetectionStates();
  SLdrPhysicsTriggerDetectionStates(SLdrPhysicsTriggerDetectionStates&& other) = default;
  ~SLdrPhysicsTriggerDetectionStates() override;
  SLdrPhysicsTriggerDetectionStates& operator=(SLdrPhysicsTriggerDetectionStates&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< ITriggerDetectionStates > BuildTypedefInterface(const rstl::rc_ptr< SLdrITriggerDetectionStates >& self) const override;
  rstl::auto_ptr< CPhysicsTriggerDetectionStates > BuildTypedef(const rstl::rc_ptr< SLdrPhysicsTriggerDetectionStates >& self) const;

  static void Load(SLdrPhysicsTriggerDetectionStates& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhysicsTriggerDetectionStates& from, SLdrPhysicsTriggerDetectionStates& to);
  static SLdrPhysicsTriggerDetectionStates MakeCopy(const SLdrPhysicsTriggerDetectionStates& from);
};
CHECK_SIZEOF(SLdrPhysicsTriggerDetectionStates, 0x18);
