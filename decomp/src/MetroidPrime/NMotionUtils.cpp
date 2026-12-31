#include "MetroidPrime/NMotionUtils.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Simd.hpp"

namespace NMotionUtils {

static constexpr float skMaxFloat = 3.4028235e+38f;
static constexpr float skMaxTime = 8.f;
static constexpr float skTiny = 1e-5f;

bool PredictLinearProjectileIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                         const CVector3f& velocity, CVector3f& hit) {
  const CVector3f delta = target - from;
  float times[2];
  const uint count = uint(CMath::SolveQuadratic(velocity.MagSquared() - speed * speed,
                                                2.f * CVector3f::Dot(delta, velocity), delta.MagSquared(), times));
  for (uint i = 0; i < count; ++i) {
    const float time = times[i];
    if (time > 0.f) {
      hit = time * velocity + target;
      return true;
    }
  }
  return false;
}

bool PredictLinearProjectileIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                         const CVector3f& velocity, const CVector3f& acceleration, CVector3f& hit) {
  const CVector3f delta = target - from;
  const float coefficients[5] = {
      delta.MagSquared(),
      2.f * CVector3f::Dot(delta, velocity),
      CVector3f::Dot(delta, acceleration) + velocity.MagSquared() - speed * speed,
      CVector3f::Dot(acceleration, velocity),
      acceleration.MagSquared() * 0.25f,
  };
  float times[4];
  const uint count = uint(CMath::SolveQuartic(coefficients, times));
  for (uint i = 0; i < count; ++i) {
    const float time = times[i];
    if (time > 0.f) {
      hit = time * velocity + target + (time * time * 0.5f) * acceleration;
      return true;
    }
  }
  return false;
}

// Level, from one place to another.
static inline CVector3f LevelDelta(const CVector3f& to, const CVector3f& from) {
  return CVector3f(to.GetX() - from.GetX(), 0.f, to.GetZ() - from.GetZ());
}

bool PredictLinearProjectileOrbitalIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                                const CVector3f& velocity, const CVector3f& center, float dt,
                                                CVector3f& hit) {
  if (!(speed > 0.f)) {
    return false;
  }
  if (!velocity.IsNormalizable()) {
    hit = target;
    return true;
  }
  CVector3f outward = LevelDelta(target, center);
  if (!outward.IsNormalizable()) {
    return PredictLinearProjectileIntersection(from, speed, target, velocity, hit);
  }

  CVector3f position = target;
  CVector3f current = velocity;
  float time = (position - from).Magnitude() / speed;
  CVector3f direction = outward.AsNormalized();
  const float tangential = CVector3f::Dot(current, CVector3f::Cross(direction, CVector3f::skUpVector));
  const float radial = CVector3f::Dot(current, direction);
  float lastTime = skMaxFloat;
  float elapsed = 0.f;
  while (time < lastTime && elapsed < skMaxTime) {
    if (time < 0.f || __builtin_fabsf(time - dt) < skTiny) {
      hit = position;
      return true;
    }
    position += current * dt;
    outward = LevelDelta(position, center);
    if (!outward.IsNormalizable()) {
      return false;
    }
    direction = outward.AsNormalized();
    current = radial * direction + tangential * CVector3f::Cross(direction, CVector3f::skUpVector);
    lastTime = time;
    const float distance = (position - from).Magnitude();
    elapsed += dt;
    time = distance / speed - elapsed;
  }
  return false;
}

bool PredictLinearProjectileOrbitalIntersection(const CVector3f& from, float speed, const CVector3f& target,
                                                const CVector3f& velocity, const CVector3f& acceleration,
                                                const CVector3f& center, float dt, CVector3f& hit) {
  if (!(speed > 0.f)) {
    return false;
  }
  CVector3f outward = LevelDelta(target, center);
  if (!velocity.IsNormalizable() || !outward.IsNormalizable()) {
    return PredictLinearProjectileIntersection(from, speed, target, velocity, acceleration, hit);
  }

  CVector3f position = target;
  CVector3f current = velocity;
  float time = (position - from).Magnitude() / speed;
  CVector3f direction = outward.AsNormalized();
  const float tangential = CVector3f::Dot(current, CVector3f::Cross(direction, CVector3f::skUpVector));
  const float radial = CVector3f::Dot(current, direction);
  float lastTime = skMaxFloat;
  float elapsed = 0.f;
  while (time < lastTime && elapsed < skMaxTime) {
    if (time < 0.f || __builtin_fabsf(time - dt) < skTiny) {
      hit = position;
      return true;
    }
    position += current * dt;
    const float distance = (position - from).Magnitude();
    outward = LevelDelta(position, center);
    if (!outward.IsNormalizable()) {
      return false;
    }
    elapsed += dt;
    lastTime = time;
    time = distance / speed - elapsed;
    direction = outward.AsNormalized();
    current = radial * direction + tangential * CVector3f::Cross(direction, CVector3f::skUpVector) +
              (current.GetY() * CVector3f::skUpVector + acceleration * dt);
  }
  return false;
}

bool CalculateBestArcProjectileLaunchAngle(float speed, float gravity, float time, const CVector3f& delta,
                                           float distance, float& cosine, float& sine) {
  const float length = speed * time;
  cosine = skMaxFloat;
  sine = skMaxFloat;
  if (__builtin_fabsf(length) < skTiny) {
    return false;
  }
  const float levelCosine = distance / length;
  if (levelCosine <= 1.f) {
    cosine = levelCosine;
    sine = CMath::SqrtF(1.f - levelCosine * levelCosine);
  }
  const float heightSine = (gravity * 0.5f * time * time + delta.GetY()) / length;
  const float steepness = __builtin_fabsf(heightSine);
  if (steepness <= 1.f && steepness < sine) {
    sine = heightSine;
    cosine = CMath::SqrtF(1.f - heightSine * heightSine);
  }
  return sine <= 1.f;
}

float ProcessArcProjectileIntersection(const CVector3f& from, float speed, float gravity, const CVector3f& target,
                                       float time, float dt, CVector3f& direction, CVector3f& hit) {
  const CVector3f delta = target - from;
  const CVector3f level(delta.GetX(), 0.f, delta.GetZ());
  const float distance = level.Magnitude();
  float cosine;
  float sine;
  if (!CalculateBestArcProjectileLaunchAngle(speed, gravity, time, delta, distance, cosine, sine)) {
    return skMaxFloat;
  }
  const float before = time - dt * 0.5f;
  const float after = dt * 0.5f + time;
  const float levelSpeed = cosine * speed;
  const float climb = sine * speed;
  const float fall = gravity * 0.5f;
  const float distanceBefore = before * levelSpeed;
  const float distanceAfter = after * levelSpeed;
  const float heightBefore = before * climb + from.GetY() - before * (fall * before);
  const float heightAfter = after * climb + from.GetY() - after * (fall * after);
  const float height = target.GetY();
  if (distanceBefore <= distance && distanceAfter >= distance &&
      ((heightBefore >= height && heightAfter <= height) || (heightBefore <= height && heightAfter >= height))) {
    direction = cosine * (level / distance);
    direction.SetY(sine);
    hit = target;
    return 0.f;
  }
  const float distanceError = CMath::FastMax(distance - distanceBefore, distance - distanceAfter);
  const float heightError = CMath::FastMax(height - heightBefore, height - heightAfter);
  return distanceError * distanceError + heightError * heightError;
}

float ComputeNumSimStepAdvancesFromError(float lastError, float error, float lastSteps) {
  float steps = 1.f;
  if (lastError < skMaxFloat && error < skMaxFloat && lastSteps > 0.f) {
    const float half = error * 0.5f;
    steps = CMath::CeilingF(half);
    const float rate = __builtin_fabsf(lastError - error) / lastSteps;
    if (rate > 0.f) {
      steps = CMath::FastMin(steps, CMath::CeilingF(half / rate));
    }
  }
  return CMath::Clamp(1.f, steps, 30.f);
}

// One step of the estimate, 0 for anything not above 0.
static inline float SqrtEstimateF(float v) {
  const float32x2_t value = vset_lane_f32(v, vdup_n_f32(1.f), 0);
  float32x2_t estimate = vrsqrte_f32(value);
  estimate = vmul_f32(estimate, vrsqrts_f32(value, vmul_f32(estimate, estimate)));
  estimate = vreinterpret_f32_u32(vbic_u32(vreinterpret_u32_f32(estimate), vclez_f32(value)));
  return v * vget_lane_f32(estimate, 0);
}

bool PredictArcProjectileIntersection(float pitch, float speed, const CVector3f& from, float gravity,
                                      const CVector3f& target, const CVector3f& velocity,
                                      const CVector3f& acceleration, CVector3f& launchVelocity, CVector3f& hit) {
  // The results may go where these are.
  const CVector3f start = from;
  const CVector3f speeds = velocity;
  const CVector3f accel = acceleration;
  const float cosine = CMath::FastCosR(pitch);
  const float sine = CMath::FastSinR(pitch);
  const CVector3f delta = target - start;
  const float fall = accel.GetY() + gravity;
  const bool isLevel = __builtin_fabsf(sine) < skTiny;
  // Both sides are multiplied with whichever of the two isn't 0.
  const float invCosine = isLevel ? ReciprocalEstimateF(cosine) : 1.f;
  const float invSine = isLevel ? 1.f : ReciprocalEstimateF(sine);
  const float levelScale = isLevel ? sine * invCosine : 1.f;
  const float heightScale = isLevel ? 1.f : cosine * invSine;

  const float x = delta.GetX() * levelScale;
  const float vx = speeds.GetX() * levelScale;
  const float ax = accel.GetX() * (levelScale * 0.5f);
  const float y = delta.GetY() * heightScale;
  const float vy = speeds.GetY() * heightScale;
  const float ay = fall * (heightScale * 0.5f);
  const float z = delta.GetZ() * levelScale;
  const float vz = speeds.GetZ() * levelScale;
  const float az = accel.GetZ() * (levelScale * 0.5f);
  const float coefficients[5] = {
      y * y - x * x - z * z,
      2.f * (y * vy - x * vx - z * vz),
      vy * vy - vx * vx - vz * vz + 2.f * (y * ay - x * ax - z * az),
      2.f * (vy * ay - vx * ax - vz - az), // sic: the last two aren't multiplied
      ay * ay - ax * ax - az * az,
  };
  float times[4];
  const uint count = uint(CMath::SolveQuartic(coefficients, times));
  if (count == 0) {
    return false;
  }

  const float halfAx = accel.GetX() * 0.5f;
  const float halfAz = accel.GetZ() * 0.5f;
  float bestTime = -skMaxFloat;
  float bestSpeed = -skMaxFloat;
  if (isLevel) {
    for (uint i = 0; i < count; ++i) {
      const float time = times[i];
      if (time > 0.f) {
        const float dx = delta.GetX() + speeds.GetX() * time + time * (halfAx * time);
        const float dz = delta.GetZ() + speeds.GetZ() * time + time * (halfAz * time);
        const float needed = invCosine * (SqrtEstimateF(dx * dx + dz * dz) * ReciprocalEstimateF(time));
        if (needed > 0.f && (bestSpeed <= 0.f || (bestSpeed - speed) * (bestSpeed - speed) >
                                                     (needed - speed) * (needed - speed))) {
          bestTime = time;
          bestSpeed = needed;
        }
      }
    }
  } else {
    const float halfFall = fall * 0.5f;
    for (uint i = 0; i < count; ++i) {
      const float time = times[i];
      if (time > 0.f) {
        const float needed =
            invSine * (halfFall * time + (speeds.GetY() + delta.GetY() * ReciprocalEstimateF(time)));
        if (needed > 0.f && (bestSpeed <= 0.f || (bestSpeed - speed) * (bestSpeed - speed) >
                                                     (needed - speed) * (needed - speed))) {
          bestTime = time;
          bestSpeed = needed;
        }
      }
    }
  }
  if (bestSpeed <= 0.f) {
    return false;
  }

  float dirX = 1.f;
  float dirZ = 0.f;
  if (!(__builtin_fabsf(cosine) < skTiny)) {
    const float scale = ReciprocalEstimateF(cosine * bestSpeed * bestTime);
    dirX = (delta.GetX() + speeds.GetX() * bestTime + bestTime * (halfAx * bestTime)) * scale;
    dirZ = (delta.GetZ() + speeds.GetZ() * bestTime + bestTime * (halfAz * bestTime)) * scale;
  }
  launchVelocity = CVector3f(bestSpeed * (cosine * dirX), sine * bestSpeed, bestSpeed * (cosine * dirZ));
  hit.SetX(start.GetX() + bestTime * launchVelocity.GetX());
  hit.SetY(start.GetY() + bestTime * launchVelocity.GetY() + bestTime * (gravity * -0.5f * bestTime));
  hit.SetZ(start.GetZ() + bestTime * launchVelocity.GetZ());
  return true;
}

// Straight up if there is no direction.
static inline CVector3f DirectionTo(const CVector3f& to, const CVector3f& from) {
  const CVector3f delta = to - from;
  return delta.IsNormalizable() ? delta.AsNormalized() : CVector3f(0.f, 1.f, 0.f);
}

bool PredictArcProjectileIntersection(const CVector3f& from, float speed, float gravity, const CVector3f& target,
                                      const CVector3f& velocity, const CVector3f& acceleration, float dt,
                                      CVector3f& direction, CVector3f& hit) {
  if (__builtin_fabsf(gravity) < skTiny) {
    if (PredictLinearProjectileIntersection(from, speed, target, velocity, acceleration, hit)) {
      direction = DirectionTo(hit, from);
      return true;
    }
    return false;
  }

  float lastError = skMaxFloat;
  float steps = 1.f;
  for (float time = dt; time <= skMaxTime; time += steps * dt) {
    CVector3f position = time * velocity + target + time * (time * (0.5f * acceleration));
    position.SetY(CMath::FastMax(target.GetY(), position.GetY()));
    const float error = ProcessArcProjectileIntersection(from, speed, gravity, position, time, dt, direction, hit);
    if (error <= 0.f) {
      return true;
    }
    steps = ComputeNumSimStepAdvancesFromError(lastError, error, steps);
    lastError = error;
  }
  return false;
}

bool PredictArcProjectileOrbitalIntersection(const CVector3f& from, float speed, float gravity,
                                             const CVector3f& target, const CVector3f& velocity,
                                             const CVector3f& acceleration, const CVector3f& center, float dt,
                                             CVector3f& direction, CVector3f& hit) {
  if (__builtin_fabsf(gravity) < skTiny) {
    if (PredictLinearProjectileOrbitalIntersection(from, speed, target, velocity, acceleration, center, dt, hit)) {
      direction = DirectionTo(hit, from);
      return true;
    }
    return false;
  }

  const COrbitalCalculations orbit(target, velocity, acceleration, center);
  float lastError = skMaxFloat;
  float steps = 1.f;
  for (float time = dt; time <= skMaxTime; time += steps * dt) {
    const CVector3f position = orbit.PredictPosition(time);
    const float error = ProcessArcProjectileIntersection(from, speed, gravity, position, time, dt, direction, hit);
    if (error <= 0.f) {
      return true;
    }
    steps = ComputeNumSimStepAdvancesFromError(lastError, error, steps);
    lastError = error;
  }
  return false;
}

CVector3f COrbitalCalculations::PredictPosition(float time) const {
  if (!(mRadius > 1.1920929e-07f)) {
    return mPosition;
  }
  const float radius = mRadius + mRadialSpeed * time;
  if (!(radius > 1.1920929e-07f)) {
    return mCenter;
  }
  const float distance = mTangentialSpeed * time;
  const float angle = (1.f / mRadius * distance + distance / radius) * 0.5f;
  const float cosine = CMath::FastCosR(angle);
  const float sine = CMath::FastSinR(angle);
  const CVector3f offset = mTransform.Rotate(CVector3f(radius * sine, 0.f, radius * cosine));
  const float height = mPosition.GetY() + mVelocity.GetY() * time + mAcceleration.GetY() * 0.5f * time * time;
  return CVector3f(mCenter.GetX() + offset.GetX(), CMath::FastMax(mPosition.GetY(), height),
                   mCenter.GetZ() + offset.GetZ());
}

COrbitalCalculations::COrbitalCalculations(const CVector3f& position, const CVector3f& velocity,
                                           const CVector3f& acceleration, const CVector3f& center)
: mPosition(position)
, mVelocity(velocity)
, mAcceleration(acceleration)
, mCenter(center)
, mRadius(0.f)
, mRadialSpeed(0.f)
, mTangentialSpeed(0.f)
, mTransform(CTransform4f::skIdentity) {
  const CVector3f outward = LevelDelta(position, center);
  if (outward.IsNormalizable()) {
    const CVector3f level(velocity.GetX(), 0.f, velocity.GetZ());
    mRadius = outward.Magnitude();
    const CVector3f direction = outward / mRadius;
    mRadialSpeed = CVector3f::Dot(level, direction);
    const CVector3f tangential = level - direction * mRadialSpeed;
    const float side = CVector3f::Dot(tangential, CVector3f::Cross(CVector3f::skUpVector, direction));
    const float speed = tangential.Magnitude();
    mTangentialSpeed = side >= 0.f ? speed : -speed;
    mTransform = CTransform4f::FromColumns(CVector3f(direction.GetZ(), 0.f, -direction.GetX()),
                                           CVector3f::skUpVector, direction, center);
  }
}

} // namespace NMotionUtils
