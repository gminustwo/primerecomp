#pragma once

#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "types.h"

class COutputStream;
class CPhysicsState;
class CPhysicsWorld;

// Turns forces and impulses into motion.
class IPhysicsMovementIntegrator {
public:
  // What the object's rider controller adds, and with the last one also what the forces add. Names are guesses.
  enum EApplyExtraMotion { kAEM_No, kAEM_Yes, kAEM_YesWithForces };

  virtual ~IPhysicsMovementIntegrator() = 0;
  virtual void PreApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const = 0;
  virtual void PostApplyForces(const CPhysicsWorld& world, CPhysicsState& state, float dt) const = 0;
  virtual CPhysicsMotionState PredictMotion(const CPhysicsWorld& world, const CPhysicsState& state,
                                            float dt, EApplyExtraMotion extra) const = 0;
  virtual void PutTo(COutputStream& out) const = 0;
};
inline IPhysicsMovementIntegrator::~IPhysicsMovementIntegrator() {}
