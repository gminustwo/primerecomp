#include "Kyoto/Physics/CPhysicsSweptMoverCollider.hpp"

#include "Collision/CCollidableOBBox.hpp"
#include "Collision/CCollidableSphere.hpp"
#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CSimultaneousSolver2f.hpp"
#include "Kyoto/Math/CSimultaneousSolver3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsCollisionFailsafe.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsSimulationObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/IPhysicsCollisionResultFilter.hpp"
#include "Kyoto/Physics/IPhysicsMovementIntegrator.hpp"
#include "Kyoto/Physics/NPhysicsSimulationUtils.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/growable_reserved_vector.hpp"

#include <float.h>

static const CFourCC kType('S', 'W', 'E', 'P');

// The names of all these are guesses.
static const float kNothingLeft = 0.00001f; // of the time or of the way
static const float kSkin = 0.002f;          // stops this far in front of things
static const int kMaxRounds = 5;
static const float kCreaseMin = 0.0001f;
static const float kCreasePush = 0.02f;
static const float kAlongCrease = 0.707f;
static const uint kNoFloorBehavior = 1 << 8;

static const float kSphereMargin = 0.005f;
static const float kSamePoint = 0.0001f;
static const float kFlatCorner = 0.0001f;
static const float kGrowStep = 0.0025f;
static const float kGrowEnd = 0.025f;

typedef rstl::growable_reserved_vector< CVector3f, 20 > contact_points;

CPhysicsSweptMoverCollider::CPhysicsSweptMoverCollider() {}

CPhysicsSweptMoverCollider::CPhysicsSweptMoverCollider(CInputStream& in) {}

void CPhysicsSweptMoverCollider::PutTo(COutputStream& out) const { kType.PutTo(out); }

CAABox CPhysicsSweptMoverCollider::PredictMotionBounds(const CPhysicsWorld& world, const CPhysicsState& state,
                                                       float dt) const {
  const rstl::ncrc_ptr< CCollidableObject > shape = state.GetCollisionObject();
  CAABox bounds = shape->GetTransformedAABox(state.GetTransform());
  const CPhysicsMotionState motion = state.GetMovementIntegrator()->PredictMotion(
      world, state, dt, IPhysicsMovementIntegrator::kAEM_YesWithForces);
  const CAABox end = shape->GetTransformedAABox(motion.GetTargetTransform());
  bounds.AccumulateBounds(end.GetMinPoint());
  bounds.AccumulateBounds(end.GetMaxPoint());
  return bounds.MakePaddedAABox(CVector3f(0.02f, 0.02f, 0.02f));
}

void CPhysicsSweptMoverCollider::MoveObject(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
  CPhysicsState& state = object.SimulationState();
  const IPhysicsMovementIntegrator& integrator = *state.GetMovementIntegrator();
  const CVector3f startTranslation = state.GetTranslation();
  const CQuaternion startRotation = state.GetRotation();
  const CVector3f startVelocity = state.GetVelocity();
  const float dt = world.GetTimeStep(state);
  integrator.PreApplyForces(world, state, dt);
  state.MarkLastCollisionInfo();
  CCollisionInfoList& last = state.WorkingLastCollisionInfo();
  const IPhysicsCollisionResultFilter& resultFilter = *state.GetCollisionResultFilter();

  // First along with what it stands on.
  TPhysicsObjectId rider = state.GetRiderController();
  if (rider != kInvalidPhysicsObjectId) {
    last.Clear();
    CPhysicsMotionState motion = integrator.PredictMotion(world, state, 0.f, IPhysicsMovementIntegrator::kAEM_Yes);
    CCollisionInfoList filtered;
    if (NPhysicsSimulationUtils::CheckCollision(world, object, motion.GetTargetTransform(), last) &&
        resultFilter.Filter(world, 0x12, motion, object.GetId(), last, filtered)) {
      CTransform4f safe(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
      if (state.GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_Sphere) {
        SphereFailsafe(world, object, motion.GetTargetTransform(), *state.GetCollisionFilter(), safe);
      } else {
        CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object, motion.GetTargetTransform(), safe);
      }
      motion.SetTranslation(safe.GetTranslation());
    }
    state.ApplyMotionState(motion);
    rider = kInvalidPhysicsObjectId;
  }

  // Then on its own, from hit to hit until the time is up.
  last.Clear();
  bool onFloor = false;
  CVector3f lastNormal = CVector3f::skUpVector;
  float remaining = dt;
  int creases = 0;
  int failsafes = 0;
  for (int round = 0; !(__builtin_fabsf(remaining) < kNothingLeft); ++round) {
    const CPhysicsMotionState motion =
        integrator.PredictMotion(world, state, remaining, IPhysicsMovementIntegrator::kAEM_No);
    CCollisionInfoList list;
    CCollisionInfoList filtered;
    CVector3f move = motion.GetTranslation() - state.GetTranslation();
    if (!move.IsNormalizable()) {
      state.ApplyMotionState(motion);
      break;
    }
    const float length = move.NormalizeWithMagnitude();
    const CUnitVector3f direction = AsUnitVector(move);
    float distance = length;
    const NCollisionRayCast::ERayResult result = NPhysicsSimulationUtils::CheckSweptCollision(
        world, object.GetNearList(), object, state.GetTransform(), direction, list, distance);
    if (result == NCollisionRayCast::kRR_Miss ||
        !resultFilter.Filter(world, 0, motion, object.GetId(), list, filtered)) {
      state.ApplyMotionState(motion);
      break;
    }

    if (result == NCollisionRayCast::kRR_Inside || (round == 0 && __builtin_fabsf(distance) < kNothingLeft)) {
      if (state.GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_Sphere) {
        SphereFailsafe(world, object);
      } else {
        CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object);
      }
      if (failsafes > 0 || round >= kMaxRounds) {
        NPhysicsUtils::copy_collision_info_list_into(filtered, last);
        break;
      }
      ++failsafes;
      continue;
    }
    if (result != NCollisionRayCast::kRR_Hit) {
      continue;
    }

    const CPhysicsMotionState still = integrator.PredictMotion(world, state, 0.f, IPhysicsMovementIntegrator::kAEM_No);
    distance = CMath::NeonMax(distance - (still.GetTranslation() - state.GetTranslation()).Magnitude() - kSkin, 0.f);
    const float time = CMath::NeonMax(remaining * (distance * FastReciprocalF(length)) - FLT_EPSILON, 0.f);
    if (round >= kMaxRounds && __builtin_fabsf(time) < kNothingLeft) {
      NPhysicsUtils::copy_collision_info_list_into(filtered, last);
      break;
    }

    CPhysicsMotionState hit = integrator.PredictMotion(world, state, time, IPhysicsMovementIntegrator::kAEM_No);
    const CCollisionImpact& impact = filtered.GetImpact(0);
    const CCollisionContact& theirs = impact.GetOtherContact(object.GetId());
    CUnitVector3f normal = theirs.GetNormal();
    const CCollidableObject::EObjectType shape = state.GetCollisionObject()->GetObjectType();
    if ((shape == CCollidableObject::kOT_Sphere || shape == CCollidableObject::kOT_Capsule) &&
        theirs.GetType() == CCollisionContact::kCT_Edge) {
      normal = -impact.GetContact(object.GetId()).GetNormal();
    }
    const CVector3f momentumless =
        NPhysicsUtils::calculate_surface_momentumless_impulse(theirs.GetNormal(), state.GetMomentumlessImpulse());
    const float friction = NPhysicsUtils::get_surface_friction(state, theirs.GetMaterial(), normal);
    const float restitution = NPhysicsUtils::get_surface_restitution(state, theirs.GetMaterial(), normal);
    const CVector3f impulse = NPhysicsUtils::calculate_surface_collision_impulse_with_static(
        normal, hit.GetVelocity(), restitution, friction);
    state.AddMomentumlessImpulse(momentumless);
    hit.SetVelocity(hit.GetVelocity() + impulse);

    // Two surfaces in turn without getting anywhere: along the crease between them.
    if (__builtin_fabsf(distance) < kNothingLeft) {
      if (creases > 0) {
        CVector3f crease = CVector3f::Cross(lastNormal, normal);
        if (crease.MagSquared() > kCreaseMin * kCreaseMin) {
          if (hit.GetVelocity().IsNormalizable() && CVector3f::Dot(lastNormal, normal) < 0.f) {
            crease.Normalize();
            if (__builtin_fabsf(CVector3f::Dot(crease, hit.GetVelocity().AsNormalized())) > kAlongCrease) {
              hit.SetVelocity(crease * CVector3f::Dot(crease, hit.GetVelocity()));
            }
          }
        } else {
          hit.SetTranslation(normal * kCreasePush + hit.GetTranslation());
        }
      }
      ++creases;
    } else {
      creases = 0;
    }
    lastNormal = normal;

    if (NCollisionUtils::is_floor(theirs.GetMaterial(), theirs.GetNormal()) &&
        (theirs.GetMaterial().GetBehaviors() & kNoFloorBehavior) == 0) {
      const CPhysicsObject* floor = world.GetPhysicsObjectById(theirs.GetPhysicsObjectId());
      if (floor != nullptr && floor->GetType() != NPhysicsTypes::kOT_Static &&
          floor->GetType() != NPhysicsTypes::kOT_Unknown3 &&
          static_cast< const CPhysicsSimulationObject* >(floor)->GetSimulationState().CanBeRidden()) {
        rider = floor->GetId();
      }
      onFloor = true;
    }
    remaining -= time;
    state.ApplyMotionState(hit);
    NPhysicsUtils::copy_collision_info_list_into(filtered, last);
  }

  if (!last.GetInfos().empty() &&
      NPhysicsSimulationUtils::CheckCollision_Boolean(world, object, state.GetTransform())) {
    if (state.GetCollisionObject()->GetObjectType() == CCollidableObject::kOT_Sphere) {
      SphereFailsafe(world, object);
      if (NPhysicsSimulationUtils::CheckCollision_Boolean(world, object, state.GetTransform())) {
        state.SetTranslation(startTranslation);
      }
    } else {
      CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object);
    }
  }

  if (onFloor) {
    state.SetObjectState(CPhysicsState::kOS_OnGround);
    state.SetRiderController(rider);
  } else {
    // It should be falling but isn't: something holds it.
    const float moved = state.GetTranslation().GetY() - startTranslation.GetY();
    state.SetObjectState(startVelocity.GetY() < -0.75f && moved > -0.001f ? CPhysicsState::kOS_OnGround
                                                                         : CPhysicsState::kOS_OffGround);
  }
  integrator.PostApplyForces(world, state, dt);
  state.SetPreviousTranslation(startTranslation);
  state.SetPreviousRotation(startRotation);
  state.SetPreviousVelocity(startVelocity);
  state.MarkLastCollisionInfo();
}

// A few times with the object's own filter, then once with the failsafe's, a little slower.
void CPhysicsSweptMoverCollider::SphereFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object) const {
  CPhysicsState& state = object.SimulationState();
  CTransform4f safe(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
  CTransform4f from = state.GetTransform();
  for (int i = 0; i < 3; ++i) {
    if (!SphereFailsafe(world, object, from, *state.GetCollisionFilter(), safe)) {
      break;
    }
    if (!NPhysicsSimulationUtils::CheckCollision_Boolean_NoPostFilter(world, object, safe)) {
      state.SetTranslation(safe.GetTranslation());
      return;
    }
    from = safe;
  }
  if (state.GetCollisionFailsafeFilter().get() == nullptr) {
    return;
  }
  state.SetVelocity(state.GetVelocity() * 0.9f);
  safe = CTransform4f(1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 1.f, 0.f);
  if (SphereFailsafe(world, object, state.GetTransform(), *state.GetCollisionFailsafeFilter(), safe)) {
    state.SetTranslation(safe.GetTranslation());
  }
}

static inline float distance_squared(const CVector3f& a, const CVector3f& b) { return (a - b).MagSquared(); }

// Where the middle of what a dynamic object is made of is.
static inline CVector3f get_middle(const CPhysicsState& state, const CTransform4f& xf) {
  const CCollidableObject* shape = state.GetCollisionObject().get();
  if (shape == nullptr) {
    return CVector3f(0.f, 0.f, 0.f);
  }
  if (shape->GetObjectType() == CCollidableObject::kOT_OBBox) {
    return xf * static_cast< const CCollidableOBBox* >(shape)->GetOBBox().GetTransform().GetTranslation();
  }
  return shape->GetTransformedAABox(xf).GetCenterPoint();
}

static inline void add_closest_point(const CCollisionInfoList& list, const CCollisionContact& contact,
                                     const CVector3f& center, contact_points& points) {
  switch (contact.GetType()) {
  case CCollisionContact::kCT_Face: {
    const CVector3f& point = contact.GetCollisionPoint(list);
    const CVector3f closest =
        center - contact.GetNormal() * CVector3f::Dot(center - point, contact.GetNormal());
    points.reserve_by_double_for_push_back_if_overflowed();
    points.push_back(closest);
    break;
  }
  case CCollisionContact::kCT_Edge:
    if (contact.GetPointCount() >= 2) {
      const CVector3f& start = contact.GetContactPoint(list, 0);
      const CVector3f edge = contact.GetContactPoint(list, 1) - start;
      if (edge.IsNormalizable()) {
        const CVector3f direction = edge.AsNormalized();
        const CVector3f closest = start + direction * CVector3f::Dot(direction, center - start);
        points.reserve_by_double_for_push_back_if_overflowed();
        points.push_back(closest);
      } else {
        points.reserve_by_double_for_push_back_if_overflowed();
        points.push_back(start);
      }
      break;
    }
    [[fallthrough]]; // an edge of one point
  case CCollisionContact::kCT_Point:
    points.reserve_by_double_for_push_back_if_overflowed();
    points.push_back(contact.GetCollisionPoint(list));
    break;
  }
}

struct SCloserTo {
  inline SCloserTo(const CVector3f& center) : mCenter(center) {}
  inline bool operator()(const CVector3f& a, const CVector3f& b) const {
    return distance_squared(a, mCenter) < distance_squared(b, mCenter);
  }

  const CVector3f& mCenter;
};

// The middle of a sphere that touches three points.
static inline bool rest_on_three(const contact_points& points, const CVector3f& center, float radius,
                                 CVector3f& out) {
  if (close_enough(points[0], center, kSamePoint) || close_enough(points[1], center, kSamePoint) ||
      close_enough(points[2], center, kSamePoint)) {
    return false;
  }
  const CUnitVector3f a(center - points[0]);
  const CUnitVector3f b(center - points[1]);
  const CUnitVector3f c(center - points[2]);
  // The second part should be added: the game's own mistake, kept.
  const CVector3f cross = CVector3f::Cross(b, c);
  const float volume = a.GetX() * cross.GetX() - a.GetY() * cross.GetY() + a.GetZ() * cross.GetZ();
  if (__builtin_fabsf(volume) < kFlatCorner) {
    return false;
  }
  const CSimultaneousSolver3f solver(a, CVector3f::Dot(a, points[0] + a * radius), b,
                                     CVector3f::Dot(b, points[1] + b * radius), c,
                                     CVector3f::Dot(c, points[2] + c * radius));
  if (!solver.IsSolved()) {
    return false;
  }
  out = solver.GetSolution();
  return true;
}

// A point of the line where two planes meet, by the two coordinates that change the most across it.
static inline bool find_line_point(const CVector3f& along, const CUnitVector3f& a, float d0, const CUnitVector3f& b,
                                   float d1, CVector3f& out) {
  if (!(__builtin_fabsf(along.GetX() * along.GetX() + along.GetY() * along.GetY() - 1.f) < 0.0225f)) {
    const CSimultaneousSolver2f solver(CVector2f(a.GetX(), a.GetY()), d0, CVector2f(b.GetX(), b.GetY()), d1);
    if (solver.IsSolved()) {
      out = CVector3f(solver.GetX(), solver.GetY(), 0.f);
      return true;
    }
  }
  if (!(__builtin_fabsf(__builtin_fabsf(along.GetX()) - 1.f) < 0.15f)) {
    const CSimultaneousSolver2f solver(CVector2f(a.GetX(), a.GetZ()), d0, CVector2f(b.GetX(), b.GetZ()), d1);
    if (solver.IsSolved()) {
      out = CVector3f(solver.GetX(), 0.f, solver.GetY());
      return true;
    }
  }
  const CSimultaneousSolver2f solver(CVector2f(a.GetY(), a.GetZ()), d0, CVector2f(b.GetY(), b.GetZ()), d1);
  if (solver.IsSolved()) {
    out = CVector3f(0.f, solver.GetX(), solver.GetY());
    return true;
  }
  return false;
}

// Rests the sphere on the one, two or three closest points it touches: whether it touched any and there is a place.
bool CPhysicsSweptMoverCollider::SphereFailsafe(const CPhysicsWorld& world, CPhysicsSimulationObject& object,
                                                const CTransform4f& xf, const ICollisionFilter& filter,
                                                CTransform4f& out) const {
  const TPhysicsObjectId id = object.GetId();
  out = xf;
  const CCollidableSphere& own = static_cast< const CCollidableSphere& >(*object.GetState().GetCollisionObject());
  contact_points touched;
  contact_points points;
  const CSphere larger(own.GetSphere().GetCenter(), own.GetSphere().GetRadius() + kSphereMargin);
  const CSphere sphere(own.GetTransformedSphere(out).GetCenter(), larger.GetRadius());
  const CVector3f& center = sphere.GetCenter();
  const float radius = sphere.GetRadius();
  CCollidableSphere shape(own.GetScriptObjectId(), own.GetMaterial(), larger, own.GetBehavior());
  shape.SetPhysicsObjectId(own.GetPhysicsObjectId());
  CCollisionInfoList list;
  if (!NPhysicsSimulationUtils::CheckCollision(world, object, shape, filter, out, list)) {
    return false;
  }

  bool anyDynamic = false;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& theirs = impact.GetOtherContact(id);
    const CPhysicsObject* other = world.GetPhysicsObjectById(theirs.GetPhysicsObjectId());
    const bool dynamic = other != nullptr && other->GetType() == NPhysicsTypes::kOT_Dynamic;
    add_closest_point(list, theirs, center, touched);
    anyDynamic |= dynamic;
    if (dynamic) {
      // Not if the point is on the far side of its middle.
      const CPhysicsState& otherState = static_cast< const CPhysicsSimulationObject* >(other)->GetSimulationState();
      const CTransform4f otherXf =
          otherState.GetTransformWithOffset(-object.GetSimulationState().GetOrigin().AsCVector3f());
      const CVector3f middle = get_middle(otherState, otherXf);
      if (distance_squared(middle, center) < distance_squared(middle, touched.back())) {
        touched.pop_back();
      }
    }
  }

  // Each point once, and none that lies behind another one's surface.
  for (int i = 0; i < touched.size(); ++i) {
    bool keep = true;
    for (const CVector3f& point : points) {
      if (close_enough(touched[i], point, kSamePoint)) {
        keep = false;
        break;
      }
    }
    for (int j = 0; keep && j < touched.size(); ++j) {
      if (i != j && CVector3f::Dot(center - touched[j], touched[i] - touched[j]) < 0.f) {
        keep = false;
      }
    }
    if (keep) {
      points.reserve_by_double_for_push_back_if_overflowed();
      points.push_back(touched[i]);
    }
  }

  if (points.size() >= 3) {
    if (points.size() > 3) {
      rstl::sort(points.begin(), points.end(), SCloserTo(center));
    }
    bool moved = false;
    CVector3f place;
    if (rest_on_three(points, center, radius, place)) {
      const CVector3f offset = place - center;
      if (offset.MagSquared() < radius * radius) {
        out = CTransform4f::Translate(offset) * out;
        moved = true;
      }
    }
    if (!moved) {
      while (points.size() > 2) {
        points.pop_back();
      }
    }
  }

  // Between two points a somewhat larger sphere may have to do.
  if (points.size() == 2) {
    bool moved = false;
    for (float grown = 0.f; grown < kGrowEnd; grown += kGrowStep) {
      const CSphere trial(center, grown + radius);
      if (close_enough(points[0], trial.GetCenter(), kSamePoint) ||
          close_enough(points[1], trial.GetCenter(), kSamePoint)) {
        continue;
      }
      const CUnitVector3f a(trial.GetCenter() - points[0]);
      const CUnitVector3f b(trial.GetCenter() - points[1]);
      CVector3f along = CVector3f::Cross(a, b);
      if (!along.IsNormalizable()) {
        continue;
      }
      along.Normalize();
      CVector3f place;
      if (!find_line_point(along, a, CVector3f::Dot(a, a * trial.GetRadius() + points[0]), b,
                           CVector3f::Dot(b, b * trial.GetRadius() + points[1]), place)) {
        continue;
      }
      const CVector3f offset = place + along * CVector3f::Dot(along, center - place) - center;
      if (close_enough(offset, CVector3f::skZeroVector, kSamePoint)) {
        continue;
      }
      if (offset.MagSquared() < radius * radius) {
        out = CTransform4f::Translate(offset) * out;
        moved = true;
      }
      break;
    }
    if (!moved) {
      return false;
    }
  }

  if (points.size() == 1) {
    CVector3f away = center - points[0];
    const float distance = away.NormalizeWithMagnitude();
    out = CTransform4f::Translate(away * (radius - distance)) * out;
  }

  if (anyDynamic) {
    CTransform4f safe = out;
    if (CPhysicsCollisionFailsafe::DoCollisionFailsafe(world, object, out, *object.GetState().GetCollisionFilter(),
                                                       safe)) {
      out = safe;
    }
  }
  return true;
}
