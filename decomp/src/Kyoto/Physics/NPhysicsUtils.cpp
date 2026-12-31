#include "Kyoto/Physics/NPhysicsUtils.hpp"

#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix3d.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3d.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"

#include <float.h>

namespace NPhysicsUtils {

static const float skMinDirection = 0.00001f;

// Whether it is a floor makes no difference: the game asks all the same.
float get_surface_friction(const CPhysicsState& state, const CCollisionMaterial& material,
                           const CUnitVector3f& normal) {
  NCollisionUtils::is_floor(material, normal);
  const float friction = state.GetKineticFriction() + 0.f; // as if the material had one too
  return friction < 1.f ? friction : 1.f;
}

float get_surface_restitution(const CPhysicsState& state, const CCollisionMaterial& material,
                              const CUnitVector3f& normal) {
  if ((state.GetCollisionMaterial().GetFilters() & 0x4) != 0 && NCollisionUtils::is_floor(material, normal)) {
    return 0.f;
  }
  const float restitution = state.GetRestitution() + 0.f;
  return restitution < 1.f ? restitution : 1.f;
}

CVector3f calculate_surface_momentumless_impulse(const CUnitVector3f& normal, const CVector3f& velocity) {
  const float into = CVector3f::Dot(normal, velocity);
  if (into < 0.f) {
    return normal * -into;
  }
  return CVector3f::skZeroVector;
}

CVector3f calculate_surface_collision_impulse_with_static(const CUnitVector3f& normal, const CVector3f& velocity,
                                                          float restitution, float friction) {
  const float into = CVector3f::Dot(normal, velocity);
  if (into > FLT_EPSILON) {
    return CVector3f::skZeroVector;
  }
  const CVector3f across = normal * into;
  const CVector3f along = velocity - across;
  return -(across * (restitution + 1.f) + along * friction);
}

int copy_collision_impact(const CCollisionInfoList& from, const CCollisionImpact& impact, CCollisionInfoList& to) {
  int first = -1;
  int last = -1;
  for (int i = 0; i < impact.GetFirst().GetPointCount(); ++i) {
    last = to.AddCollisionPointToPool(impact.GetFirst().GetContactPoint(from, i));
    if (first == -1) {
      first = last;
    }
  }
  int otherFirst = -1;
  int otherLast = -1;
  for (int i = 0; i < impact.GetSecond().GetPointCount(); ++i) {
    otherLast = to.AddCollisionPointToPool(impact.GetSecond().GetContactPoint(from, i));
    if (otherFirst == -1) {
      otherFirst = otherLast;
    }
  }
  return to.AddCollisionImpactToPool(CCollisionImpact(CCollisionContact(impact.GetFirst(), first, last),
                                                      CCollisionContact(impact.GetSecond(), otherFirst, otherLast)));
}

void copy_collision_info_list_into(const CCollisionInfoList& from, CCollisionInfoList& to) {
  for (CCollisionInfoList::infos::const_iterator info = from.GetInfos().begin(); info != from.GetInfos().end();
       ++info) {
    copy_collision_info(from, *info, to);
  }
}

void copy_collision_info(const CCollisionInfoList& from, const CCollisionInfo& info, CCollisionInfoList& to) {
  CCollisionInfo copy;
  for (int i = 0; i < info.GetImpactCount(); ++i) {
    copy.AddImpact(copy_collision_impact(from, info.GetImpact(from, i), to));
  }
  to.AddCollisionInfo(copy);
}

CVector3f ground_movement_collision_damping(const CVector3f& velocity, const CVector3f& normal, float across,
                                            float along) {
  const float into = CVector3f::Dot(normal, velocity);
  if (into < 0.f) {
    const CVector3f part = normal * into;
    return (velocity - part) * along - part * across;
  }
  return velocity;
}

TPhysicsObjectId get_simulation_rider_controller(const CPhysicsObject& object) {
  return static_cast< const CPhysicsSimulationObject& >(object).GetSimulationState().GetRiderController();
}

CVector3f get_rider_controller_offset(const CPhysicsWorld& world, const CPhysicsObject& object) {
  if (get_simulation_rider_controller(object) == kInvalidPhysicsObjectId) {
    return CVector3f::skZeroVector;
  }
  return get_rider_controller_offset(world,
                                     static_cast< const CPhysicsSimulationObject& >(object).GetSimulationState());
}

CVector3f get_rider_controller_offset(const CPhysicsWorld& world, const CPhysicsState& state) {
  const CPhysicsObject* object = world.GetPhysicsObjectById(state.GetRiderController());
  if (object == nullptr) {
    return CVector3f::skZeroVector;
  }
  const CPhysicsState& controller = static_cast< const CPhysicsSimulationObject* >(object)->GetSimulationState();
  const CVector3f translation = controller.GetTranslation();
  const CVector3f previous = controller.GetPreviousTranslation();
  CVector3f turned(0.f, 0.f, 0.f);
  if (!(controller.GetRotation() == controller.GetPreviousRotation())) {
    CVector3f point = state.GetTranslation();
    if (state.GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_AABox) {
      // A box is turned by where it touches farthest from the controller's middle.
      CCollisionInfoList list;
      if (CCollidableObject::GetCollision(*state.GetCollisionObject(), state.GetTransform(),
                                          *controller.GetCollisionObject(), controller.GetTransform(),
                                          *state.GetCollisionFilter(), list)) {
        float farthest = (point - previous).MagSquared();
        for (int i = 0; i < list.GetPointCount(); ++i) {
          const CVector3f& touching = list.GetPoint(i);
          const float distance = (touching - previous).MagSquared();
          if (distance > farthest) {
            farthest = distance;
            point = touching;
          }
        }
      }
    }
    const CVector3f arm = point - previous;
    const CQuaternion& from = controller.GetPreviousRotation();
    const CQuaternion undo(from.GetScalar(), -from.GetVector());
    if (close_enough(controller.GetRotation(), from, 0.005f)) {
      const CMatrix3d undoMatrix = CAxisAngle::ToMatrix3d(CAxisAngle::FromQuaternion(undo));
      const CMatrix3d matrix = CAxisAngle::ToMatrix3d(CAxisAngle::FromQuaternion(controller.GetRotation()));
      const CMatrix3d turn = matrix * undoMatrix;
      const CVector3d preciseArm(arm);
      turned = (turn * preciseArm - preciseArm).AsCVector3f();
    } else {
      turned = CQuaternion::Multiply(undo, controller.GetRotation()).TransformLocal(arm) - arm;
    }
  }
  return translation - previous + turned;
}

bool is_contact_below_offset(const CCollisionInfoList& list, const CCollisionContact& contact, float offset) {
  for (int i = 0; i < contact.GetPointCount(); ++i) {
    if (contact.GetContactPoint(list, i).GetY() > offset) {
      return false;
    }
  }
  return true;
}

static inline bool is_behind_wall(const CCollisionContact& contact, const CCollisionContact& wall,
                                  const CCollisionInfoList& list) {
  const CVector3f& point = wall.GetCollisionPoint(list);
  if (wall.GetNormal().GetY() > FLT_EPSILON) {
    return false;
  }
  const float constant = CVector3f::Dot(wall.GetNormal(), point);
  float top = -FLT_MAX;
  for (int i = 0; i < wall.GetPointCount(); ++i) {
    top = CMath::FastMax(top, wall.GetContactPoint(list, i).GetY());
  }
  bool below = true;
  for (int i = 0; i < contact.GetPointCount() && below; ++i) {
    const CVector3f& at = contact.GetContactPoint(list, i);
    if (CVector3f::Dot(wall.GetNormal(), at) - constant > FLT_EPSILON) {
      return false;
    }
    below = !(at.GetY() + 0.002f > top);
  }
  return below;
}

bool is_floor_contact_behindwall(const TPhysicsObjectId& id, const CCollisionContact& contact,
                                 const CCollisionInfoList& list) {
  if (!NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
    return false;
  }
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& other = impact.GetOtherContact(id);
    if (NCollisionUtils::is_wall(other.GetMaterial(), other.GetNormal()) && is_behind_wall(contact, other, list)) {
      return true;
    }
  }
  return false;
}

CVector3f build_inverted_ray(const CVector3f& direction) {
  return CVector3f(__builtin_fabsf(direction.GetX()) < skMinDirection ? 0.f : 1.f / direction.GetX(),
                   __builtin_fabsf(direction.GetY()) < skMinDirection ? 0.f : 1.f / direction.GetY(),
                   __builtin_fabsf(direction.GetZ()) < skMinDirection ? 0.f : 1.f / direction.GetZ());
}

// One axis of the box: where the ray goes in and out.
static inline bool invray_clip(float start, float inverted, float min, float max, float& enter, float& leave) {
  if (__builtin_fabsf(inverted) < skMinDirection) {
    return !(start < min) && !(start > max);
  }
  const float near = (inverted < 0.f ? max - start : min - start) * inverted;
  const float far = (inverted < 0.f ? min - start : max - start) * inverted;
  enter = CMath::FastMax(enter, near);
  leave = CMath::FastMin(leave, far);
  return true;
}

bool invray_check_aabox_boolean(const CVector3f& start, const CVector3f& invertedDirection, float length,
                                const CAABox& box) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  float enter = 0.f;
  float leave = length;
  if (!invray_clip(start.GetX(), invertedDirection.GetX(), min.GetX(), max.GetX(), enter, leave) ||
      !invray_clip(start.GetY(), invertedDirection.GetY(), min.GetY(), max.GetY(), enter, leave) ||
      !invray_clip(start.GetZ(), invertedDirection.GetZ(), min.GetZ(), max.GetZ(), enter, leave)) {
    return false;
  }
  return !(leave < enter) && !(leave <= 0.f);
}

CVector3f aabox_moment_of_inertia(const CAABox& box, const CVector3f& center, float mass) {
  const CVector3f& min = box.GetMinPoint();
  const CVector3f& max = box.GetMaxPoint();
  const float x = CMath::FastMax(__builtin_fabsf(min.GetX() - center.GetX()), __builtin_fabsf(max.GetX() - center.GetX()));
  const float y = CMath::FastMax(__builtin_fabsf(min.GetY() - center.GetY()), __builtin_fabsf(max.GetY() - center.GetY()));
  const float z = CMath::FastMax(__builtin_fabsf(min.GetZ() - center.GetZ()), __builtin_fabsf(max.GetZ() - center.GetZ()));
  const float scale = mass * (1.f / 12.f);
  return CVector3f(scale * (y * y + z * z), scale * (x * x + z * z), scale * (x * x + y * y));
}

CVector3f sphere_moment_of_inertia(const CSphere& sphere, const CVector3f&, float mass) {
  return CVector3f::skOneVector * (sphere.GetRadius() * sphere.GetRadius() * 0.4f) * mass;
}

CVector3f get_angular_inertia_from_velocity(const CPhysicsObject& object, const CAxisAngle& velocity) {
  const CMatrix3f rotation = object.GetState().GetRotation().BuildTransform();
  const CVector3f& moment = object.GetState().GetMomentOfInertia();
  const CMatrix3f inertia(moment.GetX(), 0.f, 0.f, 0.f, moment.GetY(), 0.f, 0.f, 0.f, moment.GetZ());
  return rotation.TransposeMultiply(rotation * inertia * velocity);
}

} // namespace NPhysicsUtils
