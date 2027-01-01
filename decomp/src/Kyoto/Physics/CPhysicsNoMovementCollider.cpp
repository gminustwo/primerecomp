#include "Kyoto/Physics/CPhysicsNoMovementCollider.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"

static const CFourCC kType('N', 'O', 'M', 'O');

void CPhysicsNoMovementCollider::MoveObject(const CPhysicsWorld&, CPhysicsSimulationObject&) const {}

CAABox CPhysicsNoMovementCollider::PredictMotionBounds(const CPhysicsWorld&, const CPhysicsState& state,
                                                       float) const {
  const rstl::ncrc_ptr< CCollidableObject > object = state.GetCollisionObject();
  return object->GetTransformedAABox(state.GetTransform());
}

void CPhysicsNoMovementCollider::PutTo(COutputStream& out) const { kType.PutTo(out); }
