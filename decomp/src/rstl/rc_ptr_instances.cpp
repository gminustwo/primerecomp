#include "Collision/CCollidableAABox.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/IPhysicsMoverCollider.hpp"
#include "rstl/rc_ptr.hpp"

// The game has these wherever they were first used.
namespace rstl {
namespace rc_ptr_private {

template class rc_ptr_default_control_block< CCollidableObject >;
template class rc_ptr_default_control_block< ICollisionFilter >;
template class rc_ptr_default_control_block< IPhysicsMovementIntegrator >;
template class rc_ptr_default_control_block< IPhysicsMoverCollider >;
template class rc_ptr_emplace_control_block< CCollidableAABox >;
template class rc_ptr_emplace_control_block< CIncludeCollisionFilter >;

} // namespace rc_ptr_private
} // namespace rstl
