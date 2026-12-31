#include "MetroidPrime/Typedefs/PhysicsDriverMotion/CPhysicsDriverMotionJump.hpp"

#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CJumpCalculations.hpp"

enum EJumpCalculation { kJC_Height, kJC_Time }; // names are guesses

CPhysicsDriverMotionJump::CPhysicsDriverMotionJump(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: IPhysicsDriverMotion(properties) {}

CPhysicsDriverMotionJump::~CPhysicsDriverMotionJump() {}

TYPEDEF_CLASS_SOURCE(PhysicsDriverMotionJump, 0x38f6cb24)
TYPEDEF_CLASS_BUILDS(PhysicsDriverMotionJump, PhysicsDriverMotion)

void CPhysicsDriverMotionJump::ApplyMotion(CStateManager& mgr, CPhysicsObject& object, const CPhysicsDriverGOC& driver,
                                           const CScriptMsg& msg) const {
  const float mass = object.GetState().GetMass();
  const float weight = object.GetState().GetConstantForce().GetY();
  if (mass <= 0.f || weight >= 0.f) {
    return;
  }
  if (GetData().mStopFirst) {
    const CVector3f velocity = object.GetState().GetVelocity();
    object.Stop();
    object.State().SetVelocity(CVector3f(velocity.GetX(), 0.f, velocity.GetZ()));
  }
  const float gravity = -object.GetState().GetConstantForce().GetY() / object.GetState().GetMass();
  switch (int(GetData().mPhysicsDriverMotionJumpCalculation)) {
  case kJC_Height: {
    const float speed = CJumpCalculations::CalculateVerticalLaunchSpeed(GetData().mHeight, gravity);
    object.State().AddImpulse(CVector3f::skUpVector * (speed * object.GetState().GetMass()));
    break;
  }
  case kJC_Time:
    object.State().AddImpulse(CVector3f::skUpVector *
                              (object.GetState().GetMass() * (gravity * GetData().mTimeToApex)));
    break;
  }
}
