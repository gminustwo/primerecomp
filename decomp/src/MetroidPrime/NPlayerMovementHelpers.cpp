#include "MetroidPrime/NPlayerMovementHelpers.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CExcludeCollisionFilter.hpp"
#include "Collision/CIncludeCollisionFilter.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/COrCollisionFilter.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationMovementHandler.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPlayerDiscreteStickMovementData.hpp"
#include "libm.h"
#include "rstl/algorithm.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "Reprimed.hpp"

namespace NPlayerMovementHelpers {

static const float kMinStick = 0.1f;
static const float kRadToDeg = 57.295776f;
static const float kDegToRad = 0.017453292f;

ICollisionFilter* create_ledge_material_filter() {
  const rstl::rc_ptr< ICollisionFilter > first = rstl::make_rc_ptr< CIncludeExcludeCollisionFilter >(
      CIncludeCollisionFilter(CCollisionFilterList(NCollisionMaterial::kCF_Player)),
      CExcludeCollisionFilter(CCollisionBehaviorList(0), CCollisionFilterList(1)));
  const rstl::rc_ptr< ICollisionFilter > second = rstl::make_rc_ptr< CIncludeCollisionFilter >(
      CCollisionFilterList(NCollisionMaterial::kCF_Player));
  return NEW COrCollisionFilter(first, second);
}

float AcceleratedMoveOnAxis(float from, float to, float acceleration, float speed, float maxSpeed, float dt) {
  const float delta = to - from;
  float velocity = (delta >= 0.f ? acceleration : -acceleration) * dt + speed;
  if (!(__builtin_fabsf(maxSpeed) < 1e-5f)) {
    velocity = CMath::FastMin(CMath::FastMax(-maxSpeed, velocity), maxSpeed);
  }
  // Not beyond it.
  if (delta * (to - (velocity * dt + from)) <= 0.f) {
    velocity = delta * FastReciprocalF(dt);
  }
  return velocity;
}

float GetCosAngleThresholdToStickWall() {
  static const float skThreshold = CMath::FastCosR(0.43633232f);
  return skThreshold;
}

float GetCosAngleThresholdToFaceWall() {
  static const float skThreshold = CMath::FastCosR(0.7853982f);
  return skThreshold;
}

float GetCosAngleThresholdToStickLedge() {
  static const float skThreshold = CMath::FastCosR(0.43633232f);
  return skThreshold;
}

float GetCosAngleThresholdToFaceLedge() {
  static const float skThreshold = CMath::FastCosR(0.43633232f);
  return skThreshold;
}

float GetCullSmallVelocityThreshold() { return 0.5f; }

float GetWallStickDistance() { return 0.51f; }

float GetLedgeStickDistance() { return 0.5f; }

float LinearGrid(float from, float to, float speed, float dt) {
  const float step = speed * dt;
  return to > from ? rstl::min_val(to, step + from) : rstl::max_val(to, from - step);
}

CVector3f RedirectVector(const CVector3f& v, const CVector3f& direction) {
  if (direction.IsNormalizable()) {
    return v.Magnitude() * direction.AsNormalized();
  }
  return v;
}

float SpeedCalculation(float dt, float speed, float target, float acceleration, float deceleration) {
  if (speed > target) {
    return CMath::FastMax(speed - dt * deceleration, target);
  }
  if (speed < target) {
    return CMath::FastMin(dt * acceleration + speed, target);
  }
  return speed;
}

CVector3f VelocityCalculation(float dt, const CVector3f& velocity, const CVector3f& direction, float stick,
                              float acceleration, float minSpeed, float maxSpeed, float deceleration) {
  CVector3f result = velocity;
  const float lowest = CMath::FastMin(minSpeed, maxSpeed);
  if (stick > kMinStick) {
    const float target = stick * maxSpeed;
    const float speed = velocity.Magnitude();
    const float faster = CMath::FastMin(stick * acceleration * dt + speed, target);
    const float slower = CMath::FastMax(speed - dt * deceleration, target);
    const float newSpeed = speed > target ? slower : faster;
    result = newSpeed * direction.AsNormalizedOrZero();
  } else {
    const CVector3f drop = result * dt * deceleration;
    if (drop.MagSquared() > result.MagSquared()) {
      result = CVector3f::skZeroVector;
    } else {
      result = result - drop;
      if (close_enough(result, CVector3f::skZeroVector, 0.1f)) {
        result = CVector3f::skZeroVector;
      }
    }
  }
  if (result.Magnitude() < lowest) {
    result = lowest * result.AsNormalizedOrZero();
  }
  return result;
}

float SplineVelocityCalculation(float dt, float velocity, float direction, float stick, float acceleration,
                                float maxSpeed, float deceleration) {
  if (stick > kMinStick) {
    const float highest = stick * maxSpeed;
    const float lowest = -highest;
    if (lowest > velocity) {
      return CMath::FastMin(dt * deceleration + velocity, lowest);
    }
    if (highest < velocity) {
      return CMath::FastMax(velocity - dt * deceleration, highest);
    }
    return CMath::FastMin(CMath::FastMax(lowest, stick * acceleration * direction * dt + velocity), highest);
  }
  const float speed = __builtin_fabsf(velocity);
  const float drop = speed * dt * deceleration;
  if (drop > speed) {
    return 0.f;
  }
  const float result = (velocity >= 0.f ? -drop : drop) + velocity;
  return __builtin_fabsf(result) < 0.1f ? 0.f : result;
}

CVector3f VelocityCalculationHover(float dt, const CVector3f& velocity, const CVector3f& stick, float acceleration,
                                   float stopEpsilon, float maxSpeed, float deceleration) {
  CVector3f result = CVector3f::skZeroVector;
  if (stick.Magnitude() > kMinStick) {
    result = stick * acceleration * dt + velocity;
    if (result.MagSquared() > maxSpeed * maxSpeed) {
      result = result.AsNormalized() * maxSpeed;
    }
  } else {
    const CVector3f drop = velocity * deceleration * dt;
    if (drop.MagSquared() <= velocity.MagSquared()) {
      result = velocity - drop;
      if (close_enough(result, CVector3f::skZeroVector, stopEpsilon)) {
        result = CVector3f::skZeroVector;
      }
    }
  }
  return result;
}

CVector3f VelocityCalculationHoverFromForces(float dt, const CVector3f& velocity, const CVector3f& force,
                                             float minSpeed, float maxSpeed) {
  CVector3f result = force * dt + velocity;
  const float speedSquared = result.MagSquared();
  if (maxSpeed >= 0.f && speedSquared > maxSpeed * maxSpeed) {
    result = result.AsNormalized() * maxSpeed;
  }
  if (minSpeed > 0.f && speedSquared < minSpeed * minSpeed) {
    result = result.AsNormalizedOrZero() * minSpeed;
  }
  return result;
}

// The same rotation with a real part that isn't negative.
static inline CQuaternion make_positive(const CQuaternion& q) {
  return q.GetScalar() < 0.f ? CQuaternion(-q.GetScalar(), -q.AxisX(), -q.AxisY(), -q.AxisZ()) : q;
}

static inline CQuaternion invert(const CQuaternion& q) {
  return CQuaternion(q.GetScalar(), -q.AxisX(), -q.AxisY(), -q.AxisZ());
}

CQuaternion GetRotationToTransformQuat(const CPhysicsObject& object, const CTransform4f& xf) {
  const CQuaternion target = make_positive(CQuaternion::FromMatrix(xf.GetRotation()));
  const CQuaternion inverse = make_positive(invert(object.GetState().GetRotation()));
  return CQuaternion::Multiply(target, inverse).BuildNormalized();
}

CAxisAngle GetRotationToTransform(const CPhysicsObject& object, const CTransform4f& xf) {
  return CAxisAngle::FromQuaternion(GetRotationToTransformQuat(object, xf));
}

CQuaternion GetRotationIntoFaceDirectionQuat(const CPhysicsObject& object, const CVector3f& up,
                                             const CVector3f& direction) {
  const CVector3f right = CVector3f::Cross(direction, up).AsNormalizedOrZero();
  const CVector3f newUp = CVector3f::Cross(right, direction).AsNormalizedOrZero();
  const CTransform4f xf = CTransform4f::FromColumns(-right, newUp, direction, CVector3f::skZeroVector);
  const CQuaternion target = CQuaternion::FromMatrix(xf);
  const CQuaternion inverse = invert(object.GetState().GetRotation());
  return CQuaternion::Multiply(target, inverse).BuildNormalized();
}

CAxisAngle GetRotationIntoFaceDirection(const CPhysicsObject& object, const CVector3f& up,
                                        const CVector3f& direction) {
  return CAxisAngle::FromQuaternion(GetRotationIntoFaceDirectionQuat(object, up, direction));
}

CVector3f GetFlatCameraForwardVector(const CStateManager& mgr) {
  const CTransform4f& xf = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
  // Its up vector, when it looks up or down.
  CVector3f forward = __builtin_fabsf(xf.Get(1, 1)) < __builtin_fabsf(xf.Get(1, 2)) ? xf.GetColumn(1) : xf.GetColumn(2);
  forward.SetY(0.f);
  forward.Normalize();
  return forward;
}

CVector2f GetCameraControlVector(const CStateManager& mgr) {
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  const float up = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_CameraUp), input, CCommandFrame::kFM_Filtered);
  const float down = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_CameraDown), input, CCommandFrame::kFM_Filtered);
  const float right = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_CameraRight), input, CCommandFrame::kFM_Filtered);
  const float left = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_CameraLeft), input, CCommandFrame::kFM_Filtered);
  return CVector2f(right - left, up - down);
}

CVector3f HandleMovementPlaneClipping(const CVector3f& from, const CVector3f& to, const CPlane& plane) {
  const float toHeight = plane.GetHeight(to);
  const float fromHeight = plane.GetHeight(from);
  if (!(toHeight <= 0.f && toHeight < fromHeight)) {
    return to;
  }
  CVector3f start = from;
  if (toHeight * fromHeight <= 0.f) {
    start = plane.ClipLineSegmentVector(from, to);
  }
  // The rest goes along the plane.
  const CVector3f rest = to - start;
  return start + (rest - plane.GetNormal() * CVector3f::Dot(rest, plane.GetNormal()));
}

CVector3f GetWorldSpaceAnimationVelocityForFrame(const CStateManager& mgr, const CEntityGOC& entity, float dt) {
  return CVector3f::skZeroVector;
}

CVector3f GetTransformedAnimationVelocityForFrame(const CAnimationMovementHandler& handler, const CTransform4f& xf,
                                                  float dt) {
  return xf.Rotate(handler.GetScaledTranslation()) * FastReciprocalF(dt);
}

CVector3f CalculateDampenedStopPosition(CVector3f position, CVector3f velocity, float damping, float time) {
  float elapsed = 0.f;
  while (elapsed < time) {
    const float step = CMath::FastMin(time - elapsed, CGameArchitectureSupport::GetSimulationTimeStep());
    const CVector3f drop = velocity * step * damping;
    if (drop.MagSquared() > velocity.MagSquared()) {
      break;
    }
    velocity = velocity - drop;
    if (close_enough(velocity, CVector3f::skZeroVector, 0.1f)) {
      break;
    }
    elapsed += step;
    position = position + step * velocity;
  }
  return position;
}

float QueryLedgeHeight(const CStateManager& mgr, const CVector3f& position, const CVector3f& direction,
                       const ICollisionFilter& filter) {
  const CSphere sphere(direction * 0.6f + position + CVector3f::skUpVector * 1.75f, 0.25f);
  const CUnitVector3f down = AsUnitVector(CVector3f::skDownVector);
  float distance = 10.f;
  if (PlayerSphereCastFindFloor(mgr, sphere, down, filter, distance)) {
    distance += -1.5f;
  }
  return CMath::NeonMax(distance, 0.f);
}

bool PlayerSphereCastFindFloor(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                               const ICollisionFilter& filter, float& distance) {
  [[clang::no_destroy]] static const CExcludeCollisionFilter skMaterialFilter(CCollisionFilterList(4));
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  CCollisionInfoList list;
  return NPhysicsCollision::GetSweptCollision(world, sphere, filter, skMaterialFilter, direction, distance, list) ==
         NCollisionRayCast::kRR_Hit;
}

bool PlayerSphereCastFindWall(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                              const ICollisionFilter& filter, float& distance, CVector3f& normal,
                              CVector3f& point) {
  [[clang::no_destroy]] static const CExcludeCollisionFilter skMaterialFilter(CCollisionFilterList(4));
  const CPhysicsWorld& world = *mgr.PhysicsWorld();
  CCollisionInfoList list;
  if (NPhysicsCollision::GetSweptCollision(world, sphere, filter, skMaterialFilter, direction, distance, list) !=
      NCollisionRayCast::kRR_Hit) {
    return false;
  }
  const CCollisionContact& contact = list.GetImpact(0).GetOtherContact(kInvalidPhysicsObjectId);
  normal = contact.GetNormal();
  point = contact.GetCollisionPoint(list);
  return true;
}

bool PlayerSphereCast(const CStateManager& mgr, const CSphere& sphere, const CUnitVector3f& direction,
                      float& distance) {
  [[clang::no_destroy]] static const CIncludeCollisionFilter skFilter{
      CCollisionFilterList(NCollisionMaterial::kCF_Player)};
  [[clang::no_destroy]] static const CExcludeCollisionFilter skMaterialFilter(CCollisionFilterList(4));
  return NPhysicsCollision::GetSweptCollision_Boolean(*mgr.PhysicsWorld(), sphere, skFilter, skMaterialFilter,
                                                      direction, distance);
}

// Positive to the left.
static inline float cross_y(const CVector3f& from, const CVector3f& to) {
  return from.GetZ() * to.GetX() - from.GetX() * to.GetZ();
}

float GetSignedAngleDiff(const CVector3f& from, const CVector3f& to) {
  const float angle = CVector3f::GetAngleDiff(from, to);
  return cross_y(from, to) >= 0.f ? angle : -angle;
}

EAngleDirection GetSignedAngleDiff8WayDirection(const CVector3f& from, const CVector3f& to) {
  const float degrees = GetSignedAngleDiff(from, to) * kRadToDeg;
  if (degrees > 0.f) {
    if (degrees < 22.5f) {
      return kAD_Forward;
    }
    if (degrees < 67.5f) {
      return kAD_ForwardLeft;
    }
    if (degrees < 112.5f) {
      return kAD_Left;
    }
    return degrees < 157.5f ? kAD_BackwardLeft : kAD_Backward;
  }
  if (degrees > -22.5f) {
    return kAD_Forward;
  }
  if (degrees > -67.5f) {
    return kAD_ForwardRight;
  }
  if (degrees > -112.5f) {
    return kAD_Right;
  }
  return degrees > -157.5f ? kAD_BackwardRight : kAD_Backward;
}

EAngleDirection GetSignedAngleDiffDirection(const CVector3f& from, const CVector3f& to) {
  const float degrees = GetSignedAngleDiff(from, to) * kRadToDeg;
  if (degrees < 45.f && degrees > -45.f) {
    return kAD_Forward;
  }
  if (degrees >= 45.f && degrees <= 135.f) {
    return kAD_Left;
  }
  return degrees >= -135.f && degrees <= -45.f ? kAD_Right : kAD_Backward;
}

int SignedAngleDiffDirectionToPasDef(EAngleDirection direction) {
  switch (direction) {
  case kAD_Backward:
    return 2;
  case kAD_Left:
    return 3;
  case kAD_Right:
    return 4;
  default:
    return 1;
  }
}

CVector3f AdjustDirectionForBlindCombat(EAngleDirection direction, const CVector3f& v) {
  switch (direction) {
  case kAD_Backward:
    return CVector3f(-v.GetX(), v.GetY(), -v.GetZ());
  case kAD_Left:
    return CVector3f(-v.GetZ(), v.GetY(), v.GetX());
  case kAD_Right:
    return CVector3f(v.GetZ(), v.GetY(), -v.GetX());
  default:
    return v;
  }
}

float GetSignOfAngleDiff(const CVector3f& from, const CVector3f& to) {
  return cross_y(from, to) >= 0.f ? 1.f : -1.f;
}

EControllerDirection GetControllerDirectionFromFacingDiff(const CRelAngle& diff) {
  const float degrees = diff.AsRadians() * kRadToDeg;
  if (degrees < 45.f && degrees > -45.f) {
    return kCD_Forward;
  }
  if (degrees > 135.f || degrees < -135.f) {
    return kCD_Backward;
  }
  if (degrees >= 45.f && degrees <= 135.f) {
    return kCD_Left;
  }
  return degrees >= -135.f && degrees <= -45.f ? kCD_Right : kCD_None;
}

CVector3f FlatSlerpFaceDirection(const CVector3f& fallback, float degreesPerSecond, const CVector3f& from,
                                 const CVector3f& to, float dt) {
  const CVector3f flat = CVector3f(to.GetX(), 0.f, to.GetZ()).AsNormalizedOrZero();
  if (!flat.IsNormalizable()) {
    return fallback;
  }
  const CRelAngle angle = CRelAngle::FromRadians(degreesPerSecond * dt * kDegToRad);
  if (CVector3f::IsAngleBetweenLessThan(from, flat, angle)) {
    return flat;
  }
  return CVector3f::Slerp(from.AsNormalized(), flat.AsNormalized(), angle);
}

CVector3f SlerpFaceDirection(const CVector3f& fallback, float degreesPerSecond, const CVector3f& from,
                             const CVector3f& to, float dt) {
  if (!to.IsNormalizable()) {
    return fallback;
  }
  const CRelAngle angle = CRelAngle::FromRadians(degreesPerSecond * dt * kDegToRad);
  if (CVector3f::IsAngleBetweenLessThan(from, to, angle)) {
    return to;
  }
  return CVector3f::Slerp(from.AsNormalized(), to.AsNormalized(), angle);
}

float DiscretizeControllerMagnitude(const CAnimationController& controller,
                                    const SLdrPlayerDiscreteStickMovementData& data, float magnitude) {
  const CAnimCtrlState_Locomotion::CTimeScaledLocoAnimInfo& info =
      controller.GetLocomotionState().GetTimeScaledInfo();
  if (__builtin_fabsf(info.mSprintSpeed) < 1e-5f) {
    return magnitude;
  }
  if (data.mSprint <= magnitude) {
    return 1.f;
  }
  const float invSprintSpeed = FastReciprocalF(info.mSprintSpeed);
  const float run = info.mRunSpeed * invSprintSpeed;
  if (run > 0.f && data.mRun <= magnitude) {
    return run;
  }
  const float jog = info.mJogSpeed * invSprintSpeed;
  if (jog > 0.f && data.mJog <= magnitude) {
    return jog;
  }
  const float walk = info.mWalkSpeed * invSprintSpeed;
  return data.mWalk <= magnitude && walk > 0.f ? walk : 0.f;
}

void GetTargetYawAndPitch(const CStateManager& mgr, CRelAngle defaultPitch, CRelAngle& pitch, CRelAngle& yaw) {
  const CGameCamera& camera = mgr.DisplayManager()->GetCameraManager()->GetGameCamera(mgr);
  if (!camera.GetState().mFreelook) {
    const CTransform4f& xf = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
    yaw = CRelAngle::FromRadians(float(atan2(xf.Get(0, 2), xf.Get(2, 2))));
    pitch = defaultPitch;
    return;
  }
  const CVector3f forward = camera.GetPlacement().mTransform.GetColumn(2);
  const CVector3f flat = forward - CVector3f::skUpVector * CVector3f::Dot(forward, CVector3f::skUpVector);
  yaw = CRelAngle::FromRadians(float(atan2(forward.GetX(), forward.GetZ())));
  pitch = CRelAngle::FromRadians(float(atan2(forward.GetY(), flat.Magnitude())));
}

float ComputeFramesPerBeatForBPM(float bpm) { return 30.f / (bpm * PORT_TIME_STEP); }

float AdjustFramesPerBeatForBPM(float frames, float min, float max) {
  float result = frames;
  if (frames < min) {
    do {
      result += result;
    } while (result < min);
    if (result > max) {
      result = frames;
      do {
        result *= 1.5f;
      } while (result < min);
    }
  }
  if (result > max) {
    do {
      result *= 0.5f;
    } while (result > max);
    if (result < min) {
      if (!(frames > max)) {
        return frames;
      }
      result = frames;
      do {
        result *= 0.6666667f;
      } while (result > max);
    }
  }
  return result;
}

} // namespace NPlayerMovementHelpers
