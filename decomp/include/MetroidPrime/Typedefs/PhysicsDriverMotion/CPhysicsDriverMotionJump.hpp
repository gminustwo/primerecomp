#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPhysicsDriverMotionJump.hpp"
#include "MetroidPrime/Typedefs/PhysicsDriverMotion/IPhysicsDriverMotion.hpp"

class CPhysicsDriverMotionJump : public IPhysicsDriverMotion {
public:
  CPhysicsDriverMotionJump(const rstl::rc_ptr< STypedefInterfaceProperties >& properties);
  ~CPhysicsDriverMotionJump() override;

  TYPEDEF_CLASS(PhysicsDriverMotionJump);

  void ApplyMotion(CStateManager& mgr, CPhysicsObject& object, const CPhysicsDriverGOC& driver,
                   const CScriptMsg& msg) const override;

private:
  const SLdrPhysicsDriverMotionJump& GetData() const {
    return static_cast< const SLdrPhysicsDriverMotionJump& >(*mProperties);
  }
};
CHECK_SIZEOF(CPhysicsDriverMotionJump, 0x18);
