#pragma once

// Written by tools/sldr.py. Names and types to correct go in tools/sldr.json.

#include "MetroidPrime/ScriptLoader/LdrEnums.hpp"
#include "MetroidPrime/ScriptLoader/NScriptLoader.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPhysicsDriverMotion.hpp"

class CPhysicsDriverMotionJump;

struct SLdrPhysicsDriverMotionJump final : SLdrIPhysicsDriverMotion {
  ELdrPhysicsDriverMotionJumpCalculation mPhysicsDriverMotionJumpCalculation;
  float mHeight;
  float mTimeToApex;
  bool mStopFirst;

  SLdrPhysicsDriverMotionJump();
  SLdrPhysicsDriverMotionJump(SLdrPhysicsDriverMotionJump&& other) = default;
  ~SLdrPhysicsDriverMotionJump() override;
  SLdrPhysicsDriverMotionJump& operator=(SLdrPhysicsDriverMotionJump&& other) = default;

  ETypedefInterfaceType GetTypedefInterfaceType() const override;
  void Load(CInputStream& in, CScriptLoadContext& context) override;
  rstl::ncrc_ptr< STypedefInterfaceProperties > Clone() const override;
  rstl::auto_ptr< IPhysicsDriverMotion > BuildTypedefInterface(const rstl::rc_ptr< SLdrIPhysicsDriverMotion >& self) const override;
  rstl::auto_ptr< CPhysicsDriverMotionJump > BuildTypedef(const rstl::rc_ptr< SLdrPhysicsDriverMotionJump >& self) const;

  static void Load(SLdrPhysicsDriverMotionJump& to, CInputStream& in, CScriptLoadContext& context);
  static rstl::memory_description CalculateAllocatedMemorySize(CInputStream& in);
  static void DeepCopyTo(const SLdrPhysicsDriverMotionJump& from, SLdrPhysicsDriverMotionJump& to);
  static SLdrPhysicsDriverMotionJump MakeCopy(const SLdrPhysicsDriverMotionJump& from);
};
CHECK_SIZEOF(SLdrPhysicsDriverMotionJump, 0x18);
