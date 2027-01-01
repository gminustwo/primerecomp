#include "MetroidPrime/CSteeringBehaviorsMP1.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "MetroidPrime/CPhysicsActorMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

#include <float.h>

extern "C" {
float acosf(float);
float cosf(float);
float powf(float, float);
}

static const float kLongestTime = 4.f; // in seconds

// The names of the helpers are guesses.
static inline CVector3f Up() { return CVector3f(0.f, 1.f, 0.f); }

static inline CVector2f ToVec2f(const CVector3f& v) { return CVector2f(v.GetX(), v.GetZ()); }

static inline CVector2f operator-(const CVector2f& a, const CVector2f& b) {
  return CVector2f(a.GetX() - b.GetX(), a.GetY() - b.GetY());
}

static inline CVector3f FlatDifference(const CVector3f& a, const CVector3f& b) {
  return CVector3f(a.GetX() - b.GetX(), 0.f, a.GetZ() - b.GetZ());
}

static inline CVector3f GetForward(const CActorMP1& actor) { return actor.GetTransform().GetColumn(2); }

static inline const CActorMP1* GetActor(const CStateManager& mgr, TUniqueId id) {
  return TCastToConstPtr< CActorMP1 >(GameLogicMP1(mgr).GetObjectById(id));
}

CSteeringBehaviorsMP1::CSteeringBehaviorsMP1() : x0_(CMath::skPi / 2.f) {}

CVector3f CSteeringBehaviorsMP1::Flee(const CPhysicsActorMP1& actor, const CVector3f& from) const {
  const CVector3f delta = actor.GetTranslation() - from;
  if (delta.IsNormalizable()) {
    return delta.AsNormalized();
  }
  return GetForward(actor);
}

CVector3f CSteeringBehaviorsMP1::Seek(const CPhysicsActorMP1& actor, const CVector3f& target) const {
  const CVector3f delta = target - actor.GetTranslation();
  if (delta.IsNormalizable()) {
    return delta.AsNormalized();
  }
  return CVector3f(0.f, 0.f, 0.f);
}

CVector3f CSteeringBehaviorsMP1::Arrival(const CPhysicsActorMP1& actor, const CVector3f& dest,
                                         float dampingRadius) const {
  const CVector3f delta = dest - actor.GetTranslation();
  if (delta.IsNormalizable()) {
    const float distanceSquared = delta.MagSquared();
    const float radiusSquared = dampingRadius * dampingRadius;
    const float speed = distanceSquared < radiusSquared ? distanceSquared / radiusSquared : 1.f;
    return delta.AsNormalized() * speed;
  }
  return CVector3f(0.f, 0.f, 0.f);
}

CVector3f CSteeringBehaviorsMP1::Pursuit(const CPhysicsActorMP1& actor, const CVector3f& pos,
                                         const CVector3f& velocity, CStateManager& mgr) const {
  CVector3f target(0.f, 0.f, 0.f);
  if (!ProjectLinearIntersection(actor.GetTranslation(), actor.GetSpeed(mgr), pos, velocity, target)) {
    target = pos + velocity;
  }
  return Seek(actor, target);
}

CVector3f CSteeringBehaviorsMP1::Evasion(const CPhysicsActorMP1& actor, const CVector3f& pos,
                                         const CVector3f& velocity, CStateManager& mgr) const {
  CVector3f target(0.f, 0.f, 0.f);
  if (!ProjectLinearIntersection(actor.GetTranslation(), actor.GetSpeed(mgr), pos, velocity, target)) {
    target = pos;
  }
  return Flee(actor, target);
}

CVector3f CSteeringBehaviorsMP1::Separation(const CPhysicsActorMP1& actor, const CVector3f& pos,
                                            float separation) const {
  CVector3f result(0.f, 0.f, 0.f);
  const CVector3f delta = actor.GetTranslation() - pos;
  const float distanceSquared = delta.MagSquared();
  const float separationSquared = separation * separation;
  if (distanceSquared < separationSquared) {
    result = delta.IsNormalizable() ? delta.AsNormalized() * (1.f - distanceSquared / separationSquared)
                                    : GetForward(actor);
  }
  return result;
}

CVector3f CSteeringBehaviorsMP1::Alignment(const CPhysicsActorMP1& actor,
                                           rstl::reserved_vector< TUniqueId, 1024 >& list,
                                           const CStateManager& mgr) const {
  CVector3f result(0.f, 0.f, 0.f);
  if (!list.empty()) {
    for (int i = 0; i < list.size(); ++i) {
      if (const CActorMP1* const other = GetActor(mgr, list[i])) {
        result += GetForward(*other);
      }
    }
    result = result * (1.f / list.size());
  }
  return result * (CVector3f::GetAngleDiff(GetForward(actor), result) / CMath::skPi);
}

CVector3f CSteeringBehaviorsMP1::Cohesion(const CPhysicsActorMP1& actor,
                                          rstl::reserved_vector< TUniqueId, 1024 >& list, float dampingRadius,
                                          const CStateManager& mgr) const {
  CVector3f center(0.f, 0.f, 0.f);
  if (!list.empty()) {
    for (int i = 0; i < list.size(); ++i) {
      if (const CActorMP1* const other = GetActor(mgr, list[i])) {
        center += other->GetTranslation();
      }
    }
    return Arrival(actor, center * (1.f / list.size()), dampingRadius);
  }
  return center;
}

CVector2f CSteeringBehaviorsMP1::Flee2D(const CPhysicsActorMP1& actor, const CVector2f& from) const {
  const CVector2f delta = ToVec2f(actor.GetTranslation()) - from;
  if (delta.MagSquared() > FLT_EPSILON) {
    return delta.AsNormalized();
  }
  return ToVec2f(GetForward(actor));
}

CVector2f CSteeringBehaviorsMP1::Seek2D(const CPhysicsActorMP1& actor, const CVector2f& target) const {
  const CVector2f delta = target - ToVec2f(actor.GetTranslation());
  if (delta.MagSquared() > FLT_EPSILON) {
    return delta.AsNormalized();
  }
  return CVector2f(0.f, 0.f);
}

CVector2f CSteeringBehaviorsMP1::Arrival2D(const CPhysicsActorMP1& actor, const CVector2f& dest,
                                           float dampingRadius) const {
  const CVector2f delta = dest - ToVec2f(actor.GetTranslation());
  const float distanceSquared = delta.MagSquared();
  if (distanceSquared > FLT_EPSILON) {
    const float radiusSquared = dampingRadius * dampingRadius;
    const float speed = distanceSquared < radiusSquared ? distanceSquared / radiusSquared : 1.f;
    return speed * delta.AsNormalized();
  }
  return CVector2f(0.f, 0.f);
}

CVector2f CSteeringBehaviorsMP1::Separation2D(const CPhysicsActorMP1& actor, const CVector2f& pos,
                                              float separation) const {
  CVector2f result(0.f, 0.f);
  const CVector2f delta = ToVec2f(actor.GetTranslation()) - pos;
  const float distanceSquared = delta.MagSquared();
  const float separationSquared = separation * separation;
  if (distanceSquared < separationSquared) {
    const float speed = 1.f - distanceSquared / separationSquared;
    result = distanceSquared > FLT_EPSILON ? delta.AsNormalized() * speed : ToVec2f(GetForward(actor));
  }
  return result;
}

bool CSteeringBehaviorsMP1::SolveQuadratic(float a, float b, float c, float& xPos, float& xNeg) {
  const float discriminant = b * b - 4.f * a * c;
  if (__builtin_fabsf(a) < FLT_EPSILON || discriminant < FLT_EPSILON) {
    return false;
  }
  const float root = CMath::SqrtF(discriminant);
  xPos = (-b + root) / (2.f * a);
  xNeg = (-b - root) / (2.f * a);
  return true;
}

bool CSteeringBehaviorsMP1::SolveCubic(const rstl::reserved_vector< float, 4 >& coefficients,
                                       rstl::reserved_vector< float, 4 >& roots) {
  if (coefficients[3] != 0.f) {
    const float scale = 3.f * coefficients[3];
    const float shift = coefficients[2] / scale;
    const float p = coefficients[1] / scale - shift * shift;
    const float pCubed = p * p * p;
    const float q =
        -0.5f * (shift * shift * (2.f * shift) - (shift * coefficients[1] - coefficients[0]) / coefficients[3]);
    const float discriminant = q * q + pCubed;
    if (discriminant < 0.f) {
      const float angle = acosf(CMath::Clamp(-1.f, q / CMath::SqrtF(-pCubed), 1.f));
      const float radius = 2.f * powf(-pCubed, 1.f / 6.f);
      for (float i = 0.f; i < 2.01f; i += 1.f) {
        roots.push_back(radius * cosf((2.f * i * CMath::skPi + angle) / 3.f) - shift);
      }
      if (roots[1] < roots[0]) {
        rstl::swap(roots[0], roots[1]);
      }
      if (roots[2] < roots[1]) {
        rstl::swap(roots[1], roots[2]);
      }
      if (roots[1] < roots[0]) {
        rstl::swap(roots[0], roots[1]);
      }
    } else {
      const float root = CMath::SqrtF(discriminant);
      float positive = powf(__builtin_fabsf(q + root), 1.f / 3.f);
      float negative = powf(__builtin_fabsf(q - root), 1.f / 3.f);
      negative = q - root > 0.f ? negative : -negative;
      positive = q + root > 0.f ? positive : -positive;
      roots.push_back(positive + negative - shift);
    }

    // One step closer
    for (int i = 0; i < roots.size(); ++i) {
      float& root = roots[i];
      const float derivative = (2.f * coefficients[2] + 3.f * root * coefficients[3]) * root + coefficients[1];
      if (derivative != 0.f) {
        root -= (((coefficients[2] + root * coefficients[3]) * root + coefficients[1]) * root + coefficients[0]) /
                derivative;
      }
    }
  } else if (coefficients[2] != 0.f) {
    const float shift = 0.5f * coefficients[1] / coefficients[2];
    const float discriminant = shift * shift - coefficients[0] / coefficients[2];
    if (discriminant >= 0.f) {
      const float root = CMath::SqrtF(discriminant);
      roots.push_back(-shift - root);
      roots.push_back(-shift + root);
    }
  } else if (coefficients[1] != 0.f) {
    roots.push_back(-coefficients[0] / coefficients[1]);
  }
  return !roots.empty();
}

bool CSteeringBehaviorsMP1::SolveQuartic(const rstl::reserved_vector< float, 5 >& coefficients,
                                         rstl::reserved_vector< float, 4 >& roots) {
  rstl::reserved_vector< float, 4 > cubic;
  if (coefficients[4] == 0.f) {
    cubic.push_back(coefficients[0]);
    cubic.push_back(coefficients[1]);
    cubic.push_back(coefficients[2]);
    cubic.push_back(coefficients[3]);
    return SolveCubic(cubic, roots);
  }

  const float shift = coefficients[3] / (4.f * coefficients[4]);
  const float p = -6.f * shift * shift + coefficients[2] / coefficients[4];
  const float q = shift * (8.f * shift * shift - 2.f * coefficients[2] / coefficients[4]) +
                  coefficients[1] / coefficients[4];
  const float r = shift * (shift * (-3.f * shift * shift + coefficients[2] / coefficients[4]) -
                           coefficients[1] / coefficients[4]) +
                  coefficients[0] / coefficients[4];
  cubic.push_back(4.f * r * p - q * q);
  cubic.push_back(-8.f * r);
  cubic.push_back(-4.f * p);
  cubic.push_back(8.f);

  rstl::reserved_vector< float, 4 > cubicRoots;
  if (SolveCubic(cubic, cubicRoots)) {
    const float root = cubicRoots.back();
    const float uSquared = 2.f * root - p;
    const float u = CMath::SqrtF(uSquared);
    float v;
    if (u == 0.f) {
      v = root * root - r;
      if (v < 0.f) {
        return false;
      }
      v = CMath::SqrtF(v);
    } else {
      v = q / (2.f * u);
    }

    const float first = uSquared - (root + v) * 4.f;
    const float second = uSquared - (root - v) * 4.f;
    if (first >= 0.f) {
      const float distance = CMath::SqrtF(first);
      roots.push_back((u - distance) * 0.5f - shift);
      roots.push_back((u + distance) * 0.5f - shift);
    }
    if (second >= 0.f) {
      const float distance = CMath::SqrtF(second);
      roots.push_back((-u - distance) * 0.5f - shift);
      roots.push_back((-u + distance) * 0.5f - shift);
    }

    // One step closer
    for (int i = 0; i < roots.size(); ++i) {
      float& x = roots[i];
      const float derivative =
          ((3.f * coefficients[3] + 4.f * x * coefficients[4]) * x + 2.f * coefficients[2]) * x + coefficients[1];
      if (derivative != 0.f) {
        x -= ((((coefficients[3] + x * coefficients[4]) * x + coefficients[2]) * x + coefficients[1]) * x +
              coefficients[0]) /
             derivative;
      }
    }

    if (roots.size() > 2) {
      if (roots[2] < roots[0]) {
        rstl::swap(roots[0], roots[2]);
      }
      if (roots[3] < roots[1]) {
        rstl::swap(roots[1], roots[3]);
      }
      if (roots[1] < roots[0]) {
        rstl::swap(roots[0], roots[1]);
      }
      if (roots[3] < roots[2]) {
        rstl::swap(roots[2], roots[3]);
      }
      if (roots[2] < roots[1]) {
        rstl::swap(roots[1], roots[2]);
      }
    }
  }
  return !roots.empty();
}

bool CSteeringBehaviorsMP1::ProjectLinearIntersection(const CVector3f& origin, float speed, const CVector3f& position,
                                                      const CVector3f& velocity, CVector3f& intersection) {
  const CVector3f delta = position - origin;
  float positive, negative;
  if (SolveQuadratic(velocity.MagSquared() - speed * speed, CVector3f::Dot(delta, velocity) * 2.f, delta.MagSquared(),
                     positive, negative) &&
      negative > 0.f) {
    intersection = velocity * negative + position;
    return true;
  }
  return false;
}

bool CSteeringBehaviorsMP1::ProjectLinearIntersection(const CVector3f& origin, float speed, const CVector3f& position,
                                                      const CVector3f& velocity, const CVector3f& acceleration,
                                                      CVector3f& intersection) {
  bool result = false;
  rstl::reserved_vector< float, 5 > coefficients;
  rstl::reserved_vector< float, 4 > roots;
  const CVector3f delta = position - origin;
  coefficients.push_back(delta.MagSquared());
  coefficients.push_back(CVector3f::Dot(delta, velocity) * 2.f);
  coefficients.push_back(velocity.MagSquared() + CVector3f::Dot(delta, acceleration) - speed * speed);
  coefficients.push_back(CVector3f::Dot(velocity, acceleration));
  coefficients.push_back(acceleration.MagSquared() * 0.25f);
  if (SolveQuartic(coefficients, roots)) {
    for (int i = 0; i < roots.size(); ++i) {
      const float time = roots[i];
      if (time > 0.f) {
        result = true;
        intersection = velocity * time + position + acceleration * (time * time * 0.5f);
      }
    }
  }
  return result;
}

bool CSteeringBehaviorsMP1::ProjectOrbitalIntersection(const CVector3f& origin, float speed, const CVector3f& position,
                                                       const CVector3f& velocity, const CVector3f& orbitPoint,
                                                       CVector3f& intersection, float dt) {
  if (speed > 0.f) {
    if (!velocity.IsNormalizable()) {
      intersection = position;
      return true;
    }
    CVector3f radial = FlatDifference(position, orbitPoint);
    if (!radial.IsNormalizable()) {
      return ProjectLinearIntersection(origin, speed, position, velocity, intersection);
    }

    CVector3f currentPosition = position;
    CVector3f currentVelocity = velocity;
    float elapsed = 0.f;
    float lastRemaining = FLT_MAX;
    float remaining = (currentPosition - origin).Magnitude() / speed;
    const CVector3f outward = radial.AsNormalized();
    const float tangentialSpeed = CVector3f::Dot(currentVelocity, CVector3f::Cross(outward, Up()));
    const float radialSpeed = CVector3f::Dot(currentVelocity, outward);
    while (remaining < lastRemaining && elapsed < kLongestTime) {
      if (remaining < 0.f || close_enough(remaining, dt)) {
        intersection = currentPosition;
        return true;
      }
      currentPosition += currentVelocity * dt;
      lastRemaining = remaining;
      radial = FlatDifference(currentPosition, orbitPoint);
      if (!radial.IsNormalizable()) {
        break;
      }
      const CVector3f direction = radial.AsNormalized();
      currentVelocity = direction * radialSpeed + CVector3f::Cross(direction, Up()) * tangentialSpeed;
      elapsed += dt;
      remaining = (currentPosition - origin).Magnitude() / speed - elapsed;
    }
  }
  return false;
}

bool CSteeringBehaviorsMP1::ProjectOrbitalIntersection(const CVector3f& origin, float speed, const CVector3f& position,
                                                       const CVector3f& velocity, const CVector3f& acceleration,
                                                       const CVector3f& orbitPoint, CVector3f& intersection,
                                                       float dt) {
  if (speed > 0.f) {
    CVector3f radial = FlatDifference(position, orbitPoint);
    if (!velocity.IsNormalizable() || !radial.IsNormalizable()) {
      return ProjectLinearIntersection(origin, speed, position, velocity, acceleration, intersection);
    }

    CVector3f currentPosition = position;
    CVector3f currentVelocity = velocity;
    float elapsed = 0.f;
    float lastRemaining = FLT_MAX;
    float remaining = (currentPosition - origin).Magnitude() / speed;
    const CVector3f outward = radial.AsNormalized();
    const float tangentialSpeed = CVector3f::Dot(currentVelocity, CVector3f::Cross(outward, Up()));
    const float radialSpeed = CVector3f::Dot(currentVelocity, outward);
    while (remaining < lastRemaining && elapsed < kLongestTime) {
      if (remaining < 0.f || close_enough(remaining, dt)) {
        intersection = currentPosition;
        return true;
      }
      currentPosition += currentVelocity * dt;
      lastRemaining = remaining;
      elapsed += dt;
      remaining = (currentPosition - origin).Magnitude() / speed - elapsed;
      radial = FlatDifference(currentPosition, orbitPoint);
      if (!radial.IsNormalizable()) {
        break;
      }
      const CVector3f direction = radial.AsNormalized();
      currentVelocity = CVector3f(0.f, currentVelocity.GetY(), 0.f) + acceleration * dt;
      currentVelocity += direction * radialSpeed + CVector3f::Cross(direction, Up()) * tangentialSpeed;
    }
  }
  return false;
}

CVector3f CSteeringBehaviorsMP1::ProjectOrbitalPosition(const CVector3f& position, const CVector3f& velocity,
                                                        const CVector3f& orbitPoint, float dt, float preThinkDt) {
  CVector3f currentPosition = position;
  if (velocity.IsNormalizable()) {
    CVector3f radial = FlatDifference(position, orbitPoint);
    if (radial.IsNormalizable()) {
      CVector3f currentVelocity = velocity;
      const CVector3f outward = radial.AsNormalized();
      const float tangentialSpeed = CVector3f::Dot(currentVelocity, CVector3f::Cross(outward, Up()));
      const float radialSpeed = CVector3f::Dot(currentVelocity, outward);
      for (float elapsed = 0.f; elapsed < dt;) {
        currentPosition += currentVelocity * preThinkDt;
        radial = FlatDifference(currentPosition, orbitPoint);
        if (radial.IsNormalizable()) {
          const CVector3f direction = radial.AsNormalized();
          currentVelocity = direction * radialSpeed + CVector3f::Cross(direction, Up()) * tangentialSpeed;
        }
        const float left = dt - elapsed;
        elapsed += preThinkDt < left ? preThinkDt : left;
      }
    }
  }
  return currentPosition;
}
