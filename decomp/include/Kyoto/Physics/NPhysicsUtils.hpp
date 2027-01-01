#pragma once

#include "Collision/CCollisionInfoList.hpp"
#include "Kyoto/Math/CAxisAngle.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Physics/NPhysicsTypes.hpp"

class CAABox;
class CCollisionMaterial;
class CPhysicsObject;
class CPhysicsState;
class CPhysicsWorld;
class CSphere;

// What the mover colliders, the integrators and the collision tests share.
namespace NPhysicsUtils {
// What the material makes of the object's own.
float get_surface_friction(const CPhysicsState& state, const CCollisionMaterial& material,
                           const CUnitVector3f& normal);
float get_surface_restitution(const CPhysicsState& state, const CCollisionMaterial& material,
                              const CUnitVector3f& normal);

CVector3f calculate_surface_momentumless_impulse(const CUnitVector3f& normal, const CVector3f& velocity);
CVector3f calculate_surface_collision_impulse_with_static(const CUnitVector3f& normal, const CVector3f& velocity,
                                                          float restitution, float friction);

int copy_collision_impact(const CCollisionInfoList& from, const CCollisionImpact& impact, CCollisionInfoList& to);
void copy_collision_info_list_into(const CCollisionInfoList& from, CCollisionInfoList& to);
void copy_collision_info(const CCollisionInfoList& from, const CCollisionInfo& info, CCollisionInfoList& to);

CVector3f ground_movement_collision_damping(const CVector3f& a, const CVector3f& b, float c, float d);

TPhysicsObjectId get_simulation_rider_controller(const CPhysicsObject& object);
// How far what an object stands on has moved it.
CVector3f get_rider_controller_offset(const CPhysicsWorld& world, const CPhysicsObject& object);
CVector3f get_rider_controller_offset(const CPhysicsWorld& world, const CPhysicsState& state);

bool is_contact_below_offset(const CCollisionInfoList& list, const CCollisionContact& contact, float offset);
bool is_floor_contact_behindwall(const TPhysicsObjectId& id, const CCollisionContact& contact,
                                 const CCollisionInfoList& list);

// One divided by each part of the direction, for invray_check_aabox_boolean.
CVector3f build_inverted_ray(const CVector3f& direction);
bool invray_check_aabox_boolean(const CVector3f& start, const CVector3f& invertedDirection, float length,
                                const CAABox& box);

CVector3f aabox_moment_of_inertia(const CAABox& box, const CVector3f& center, float mass);
CVector3f sphere_moment_of_inertia(const CSphere& sphere, const CVector3f& center, float mass);
CVector3f get_angular_inertia_from_velocity(const CPhysicsObject& object, const CAxisAngle& velocity);
} // namespace NPhysicsUtils
