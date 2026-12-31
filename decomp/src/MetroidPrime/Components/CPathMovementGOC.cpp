#include "MetroidPrime/Components/CPathMovementGOC.hpp"

#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsNearList.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/Components/CPathControlGOC.hpp"
#include "MetroidPrime/Components/CPathMovementMagnetizationPointGOC.hpp"
#include "MetroidPrime/Components/CScorableTargetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathMovement.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPathMovementMagnetizationPoint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptedMotionReachedTimeEventCriteria.hpp"
#include "rstl/pair.hpp"
#include "libm.h"
#include "rstl/reserved_vector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_ReachedTime = {0x41bdb0cf};
static const NScriptMsg::EScriptEvent skSE_PassedOverPoint = {0x061f8a52};
static const NScriptMsg::EScriptEvent skSE_StoppedAtPoint = {0x214bb037};
static const NScriptMsg::EScriptEvent skSE_NoLongerStoppedAtPoint = {0xbe31446c};
static const NScriptMsg::EScriptEvent skSE_InputHeld = {0x8abb67ed};
static const NScriptMsg::EScriptEvent skSE_InputReleased = {0x4a43def6};
static const NScriptMsg::EScriptEvent skSE_ReachedStart = {0x4388c927};
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0xbf09c7c8};
static const NScriptMsg::EScriptLink skSL_Paths = {0x3b7db1e8};
static const NScriptMsg::EScriptLink skSL_MagnetizationPoints = {0x06795403};
static const NScriptMsg::EScriptLink skSL_SpeedPhase = {0xacf6b4a9};
static const NScriptMsg::EScriptLink skSL_InitialPath = {0x3f0d2160};
static const EComponentInterfaceType skPathControl = EComponentInterfaceType(-0xfdbf2dd);
static const EComponentInterfaceType skMagnetizationPoint = EComponentInterfaceType(-0x63820a79);
static const EGOComponentType skScorableTarget = EGOComponentType(0x3254e042);
static const ETypedefInterfaceType skTimeCriteria = ETypedefInterfaceType(0xe8fc4979);

static inline bool IsNear(float a, float b) {
  return __builtin_fabsf(a - b) < 1e-05f;
}

// Whether a time was reached between two others, the last one counted.
static inline bool IsTimeReached(float time, float from, float to, float first, float last) {
  return !IsNear(from, time) && (time >= first || IsNear(first, time)) && (time <= last || IsNear(last, time));
}

static inline bool IsDirection(ELdrScriptedMotionReachedTimeDirection direction, float from, float to) {
  switch (int(direction)) {
  case 0:
    return true;
  case 1:
    return from < to;
  case 2:
    return from > to;
  }
  return false;
}

static inline float SignOf(float value) { return CMath::FastFSel(value, 1.f, -1.f); }

// How far it is to another place on a path, the shorter way around if it is closed.
static inline float GetDeltaAlongSpline(const CMotionSpline& spline, float from, float to, float& distance) {
  float delta = to - from;
  distance = __builtin_fabsf(delta);
  if (spline.IsClosed() && distance > spline.GetLength() * 0.5f) {
    distance = spline.GetLength() - distance;
    delta = distance * -SignOf(delta);
  }
  return delta;
}

static inline CVector3f ProjectOnPlane(const CVector3f& v, const CVector3f& normal) {
  return (v - normal * CVector3f::Dot(normal, v)).AsNormalizedOrZero();
}

COMPONENT_CASTS_SOURCE(CPathMovementGOC, 0x1a828893)

COMPONENT_TYPE_SOURCE(CPathMovementGOC, 0x1a828893)

COMPONENT_INTERFACE_SOURCE(CPathMovementGOC, 0x1a828893)

void CPathMovementGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x40608331:
    OnAction_EnableMagnetization(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4f00f7dd:
    OnAction_StartProcessingInput(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x5d776f63:
    OnAction_StartIgnoringInput(mgr, msg);
    break;
  case 0x805b9b44:
    OnAction_StopIgnoringInput(mgr, msg);
    break;
  case 0x9d42480c:
    OnAction_StopProcessingInput(mgr, msg);
    break;
  case 0xf02fd585:
    OnAction_DisableMagnetization(mgr, msg);
    break;
  }
}

void CPathMovementGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CPathMovementGOC::OnAction_SetDebugDrawEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                    const SLdrBoolActionPayload& payload) {}

void CPathMovementGOC::OnAction_SetDebugDrawJunctionPointsEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                                  const SLdrBoolActionPayload& payload) {}

void CPathMovementGOC::OnAction_SetDebugDrawMagnetizationPointsEnabled(CStateManager& mgr, const CScriptMsg& msg,
                                                                       const SLdrBoolActionPayload& payload) {}

CPathMovementGOC::CPathMovementGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CPathMovementGOC::Think)
, mPathPosition(CVector3f::skZeroVector)
, mHeldInput(0.f, 0.f)
, mSpeed(0.f)
, mTargetSpeed(0.f)
, mPathLength(0.f)
, mPathTime(0.f)
, mMagnetizationSpeed(0.f)
, mProcessingInput(false)
, mIgnoringInput(false)
, mHoldingInput(false)
, mMagnetized(Properties< SLdrPathMovement >().x1d5_)
, mSnapped(false)
, mStopped(false)
, mStoppedAtId(kInvalidUniqueId)
, mPathId(kInvalidUniqueId)
, mMinSpeed(0.f)
, mSpeedScale(3.4028235e+38f) {
  CacheSpeedExtents();
  mVisibilityFilter = NCollisionFilterUtils::build_collision_filter(Properties< SLdrPathMovement >().x178_,
                                                                    Properties< SLdrPathMovement >().x18e_);
}

CPathMovementGOC::~CPathMovementGOC() {}

void CPathMovementGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mPathRebuiltSlot.reset();
  mPathMovedSlot.reset();
  if (mSpeedPhaseDriver.get() != nullptr) {
    mSpeedPhaseDriver->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mSpeedPhaseDriver.reset();
  }
}

void CPathMovementGOC::OnAction_StartProcessingInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mProcessingInput = true;
  }
}

void CPathMovementGOC::OnAction_StopProcessingInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mProcessingInput = false;
  }
}

void CPathMovementGOC::OnAction_StartIgnoringInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mIgnoringInput = true;
  }
}

void CPathMovementGOC::OnAction_StopIgnoringInput(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mIgnoringInput = false;
  }
}

void CPathMovementGOC::OnAction_EnableMagnetization(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMagnetized = true;
  }
}

void CPathMovementGOC::OnAction_DisableMagnetization(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mMagnetized = false;
  }
}

void CPathMovementGOC::Think(CStateManager& mgr, float dt) {
  const CTransform4f& camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr);
  const CVector3f cameraRight = camera.GetColumn(0);
  const CVector3f cameraUp = camera.GetColumn(1);
  const CVector3f cameraForward = camera.GetColumn(2);
  const CVector3f cameraPosition = camera.GetTranslation();
  CPathControlGOC* const path = static_cast< CPathControlGOC* >(mgr.ObjectManager().ComponentById(mPathId));
  const NGOCUtils::CIsActiveGOCPredicate isActive;

  const float inputX =
      mProcessingInput ? mgr.CommandFrame().GetAnalogInput(Properties< SLdrPathMovement >().x8_, mgr.GetFinalInput(),
                                                           CCommandFrame::kFM_Filtered)
                       : 0.f;
  const float inputY =
      mProcessingInput ? mgr.CommandFrame().GetAnalogInput(Properties< SLdrPathMovement >().xc_, mgr.GetFinalInput(),
                                                           CCommandFrame::kFM_Filtered)
                       : 0.f;
  CVector2f input(inputX, inputY);
  const bool wasHolding = mHoldingInput;
  mHoldingInput =
      inputX * mHeldInput.GetX() + inputY * mHeldInput.GetY() > Properties< SLdrPathMovement >().x1c8_;
  if (mHoldingInput) {
    if (!wasHolding) {
      QueueScriptMsgs(skSE_InputHeld, mgr);
      mHeldInput = input;
    }
  } else {
    if (wasHolding) {
      QueueScriptMsgs(skSE_InputReleased, mgr);
    }
    const float t = Properties< SLdrPathMovement >().x1cc_;
    mHeldInput = CVector2f((1.f - t) * mHeldInput.GetX() + t * inputX, (1.f - t) * mHeldInput.GetY() + t * inputY);
  }
  if (mIgnoringInput) {
    input = CVector2f(0.f, 0.f);
  }
  const float magnitude = input.NormalizeOrZeroWithMagnitude();

  // Let the magnetization points draw it.
  const float startLength = mPathLength;
  const bool noPath = path == nullptr || !path->IsReallyActive();
  CPathMovementMagnetizationPointGOC* nearest = nullptr;
  float nearestDistance = 3.4028235e+38f;
  float strongest = 0.f;
  bool isDrawn = false;
  bool arrived = false;
  if (noPath) {
    mMagnetizationSpeed = 0.f;
  } else {
    const CMotionSpline& spline = path->GetSpline();
    if (!(mPathPosition == EntityGOC()->Placement().mTranslation)) {
      mPathLength = spline.FindClosestLengthOnSpline(startLength, EntityGOC()->Placement().mTranslation);
    }
    const bool magnetized = mMagnetized && (!mProcessingInput || !Properties< SLdrPathMovement >().x1d7_);
    float drawnDistance = 3.4028235e+38f;
    float drawnDelta = 0.f;
    NGOCIter::CLinkedComponentRange points =
        LinkedComponentRange(mgr.GetObjectManager(), skSL_MagnetizationPoints, skMagnetizationPoint, &isActive);
    for (const TUniqueId id : points) {
      CPathMovementMagnetizationPointGOC* const point =
          static_cast< CPathMovementMagnetizationPointGOC* >(mgr.ObjectManager().ComponentById(id));
      if (point == nullptr) {
        continue;
      }
      NGOCIter::CLinkedComponentRange paths = point->GetLinkedPathControlRange(mgr, &isActive);
      if (!(rstl::find(paths.begin(), paths.end(), mPathId) != paths.end())) {
        continue;
      }
      const float length =
          spline.FindClosestLengthOnSpline(mPathLength, point->EntityGOC()->Placement().mTranslation);
      float distance;
      const float delta = GetDeltaAlongSpline(spline, mPathLength, length, distance);
      if (distance < nearestDistance) {
        nearestDistance = distance;
        nearest = point;
      }
      const SLdrPathMovement& props = Properties< SLdrPathMovement >();
      const SLdrPathMovementMagnetizationPoint& pointProps = point->GetProperties();
      if (!magnetized || !pointProps.x80_) {
        continue;
      }
      const float radius = pointProps.x81_ ? pointProps.x78_ : props.x1a4_;
      if (distance < radius) {
        const float t = distance * FastReciprocalF(radius);
        const float scale = pointProps.x82_ ? pointProps.x7c_ : props.x1a8_;
        const CMayaSpline& byInput = pointProps.x84_ ? pointProps.x40_ : props.xb8_;
        const CMayaSpline& byDistance = pointProps.x83_ ? pointProps.x8_ : props.x80_;
        const float inputScale = byInput.EvaluateAt(magnitude, nullptr);
        const float strength = scale * inputScale * byDistance.EvaluateAt(t, nullptr);
        if (Properties< SLdrPathMovement >().x1d6_
                ? strength > strongest || (distance < drawnDistance && strength == strongest)
                : distance < drawnDistance) {
          isDrawn = true;
          drawnDistance = distance;
          strongest = strength;
          drawnDelta = delta;
        }
      }
    }
    if (magnetized) {
      const float t = 1.f - powf(1.f - Properties< SLdrPathMovement >().xf0_.EvaluateAt(magnitude, nullptr), dt);
      mMagnetizationSpeed += t * (strongest - mMagnetizationSpeed);
      if (mMagnetizationSpeed * dt >= drawnDistance) {
        arrived = true;
        mPathLength = drawnDelta + mPathLength;
        mMagnetizationSpeed += t * (0.f - mMagnetizationSpeed);
      } else {
        mPathLength += CMath::FastFSel(drawnDelta, mMagnetizationSpeed, -mMagnetizationSpeed) * dt;
      }
      EntityGOC()->SetTranslation(spline.GetInterpolatedSplinePointByLength(mPathLength));
    }
  }

  // Find the path that leads to where the stick points.
  const float pointRadius = Properties< SLdrPathMovement >().x1b0_;
  const bool isAtPoint = nearestDistance <= pointRadius;
  const CEntityGOC::SPlacement& placement =
      (isAtPoint ? static_cast< CGameObjectComponent* >(nearest) : this)->EntityGOC()->Placement();
  const bool useUp = !Properties< SLdrPathMovement >().x1d4_;
  const CVector3f forward = useUp ? cameraUp : cameraForward;
  const CVector3f normal = useUp ? cameraForward : cameraUp;
  const float speed = Properties< SLdrPathMovement >().x10_.EvaluateAt(magnitude, nullptr);
  const CVector3f direction = forward * input.GetY() - cameraRight * input.GetX();
  const float step = isAtPoint ? Properties< SLdrPathMovement >().x1b0_ : speed * dt;
  const CVector3f target = placement.mTranslation + direction * step;
  const float minCos = CMath::FastCosR(
      (isAtPoint ? Properties< SLdrPathMovement >().x1bc_ : Properties< SLdrPathMovement >().x1b8_) * 0.017453292f);
  const bool hasInput = !(__builtin_fabsf(magnitude) < 1e-05f);
  const float oldTargetSpeed = mTargetSpeed;
  mTargetSpeed = 0.f;

  TUniqueId pathId = kInvalidUniqueId;
  float pathLength = mPathLength;
  CVector3f pathPosition = placement.mTranslation;
  CPathControlGOC* chosen = path;
  CPathControlGOC* newPath = nullptr;
  if (noPath || hasInput) {
    bool isOnlyPath = true;
    if (isAtPoint) {
      NGOCIter::CLinkedComponentRange paths = nearest->GetLinkedPathControlRange(mgr, &isActive);
      isOnlyPath = !(paths.begin() != paths.end()) || !(++paths.begin() != paths.end());
    }
    if (!noPath && hasInput && isOnlyPath && mHoldingInput && Properties< SLdrPathMovement >().x1d8_) {
      // The stick is still held: keep the direction, wherever the path turns.
      pathId = path->GetUniqueId();
      const float newSpeed = CMath::FastMax(__builtin_fabsf(oldTargetSpeed), speed);
      mTargetSpeed = CMath::FastFSel(oldTargetSpeed, newSpeed, -newSpeed);
    } else {
      NGOCIter::CLinkedComponentRange paths =
          isAtPoint ? nearest->GetLinkedPathControlRange(mgr, &isActive)
                    : LinkedComponentRange(mgr.GetObjectManager(), skSL_Paths, skPathControl, &isActive);
      chosen = nullptr;
      float best = 3.4028235e+38f;
      for (const TUniqueId id : paths) {
        CPathControlGOC* const candidate =
            static_cast< CPathControlGOC* >(mgr.ObjectManager().ComponentById(id));
        if (candidate == nullptr) {
          continue;
        }
        const CMotionSpline& spline = candidate->GetSpline();
        const float length = spline.FindClosestLengthOnSpline(0.f, placement.mTranslation);
        const float targetLength = spline.FindClosestLengthOnSpline(length, target);
        const CVector3f position = spline.GetInterpolatedSplinePointByLength(length);
        const CVector3f tangent =
            ProjectOnPlane(spline.GetTangentByLength(isAtPoint ? targetLength : length), normal);
        float newSpeed = 0.f;
        bool isDecided = false;
        const float radius = Properties< SLdrPathMovement >().x1b0_;
        if (!isAtPoint ||
            !((spline.GetInterpolatedSplinePointByLength(targetLength) - position).MagSquared() <
              (minCos * radius) * (minCos * radius)) ||
            !(Properties< SLdrPathMovement >().x1b0_ > 0.f)) {
          const float along = CVector3f::Dot(direction, tangent);
          if (along >= minCos) {
            newSpeed = speed;
            isDecided = true;
          } else if (along <= -minCos) {
            newSpeed = -speed;
            isDecided = true;
          }
        }
        if (isAtPoint && !isDecided && mPathId == id) {
          // It doesn't leave the point: go by where it is on the path.
          const float along =
              CVector3f::Dot(direction, ProjectOnPlane(spline.GetTangentByLength(mPathLength), normal));
          if (along >= minCos) {
            newSpeed = speed;
          } else if (along <= -minCos) {
            newSpeed = -speed;
          }
        }
        float nextLength = length + newSpeed * dt;
        if (spline.IsClosed()) {
          if (nextLength < 0.f) {
            nextLength += spline.GetLength();
          } else if (nextLength >= spline.GetLength()) {
            nextLength -= spline.GetLength();
          }
        }
        const float distance = (spline.GetInterpolatedSplinePointByLength(nextLength) - target).MagSquared() -
                               (mPathId == id ? AsReal(Properties< SLdrPathMovement >().x1b4_) : 0.f);
        if (distance < best &&
            (isAtPoint || mPathId == id || mPathId == kInvalidUniqueId ||
             (position - placement.mTranslation).MagSquared() <= (mSpeed * dt) * (mSpeed * dt))) {
          mTargetSpeed = newSpeed;
          chosen = candidate;
          pathId = id;
          pathLength = length;
          pathPosition = position;
          best = distance;
        }
      }
    }
  } else {
    pathId = path->GetUniqueId();
  }

  if (chosen != nullptr) {
    const float blend = 1.f - powf(1.f - Properties< SLdrPathMovement >().x48_.EvaluateAt(magnitude, nullptr), dt);
    float nearestLength = 0.f;
    if (path != nullptr) {
      if (nearest != nullptr) {
        nearestLength = path->GetSpline().FindClosestLengthOnSpline(
            mPathLength, nearest->EntityGOC()->Placement().mTranslation);
      }
      if (isAtPoint && pathId != mPathId) {
        // Go on to the point first.
        float distance;
        const float side = SignOf(GetDeltaAlongSpline(path->GetSpline(), mPathLength, nearestLength, distance));
        const float newSpeed = mSpeed + blend * (speed * side - mSpeed);
        if (side != SignOf(newSpeed) || __builtin_fabsf(newSpeed) * dt < distance) {
          mTargetSpeed = speed * side;
          chosen = path;
          pathId = mPathId;
        }
      }
    }
    float usedDistance = 0.f;
    if (pathId != mPathId) {
      mPathLength = pathLength;
      if ((mSpeed > 1.1920929e-07f && mTargetSpeed < -1.1920929e-07f) ||
          (mSpeed < -1.1920929e-07f && mTargetSpeed > 1.1920929e-07f)) {
        mSpeed = -mSpeed;
      }
      const float travel = __builtin_fabsf(mSpeed * dt);
      usedDistance = CMath::FastMin(travel, (pathPosition - EntityGOC()->Placement().mTranslation).Magnitude());
      usedDistance = CMath::FastFSel(mSpeed, usedDistance, -usedDistance);
    }
    mSpeed += blend * (mTargetSpeed - mSpeed);
    const CMotionSpline& spline = chosen->GetSpline();
    const CVector3f oldTangent = spline.GetTangentByLength(mPathLength);
    const float newLength = (mPathLength + mSpeed * dt) - usedDistance;
    CVector3f position = spline.GetInterpolatedSplinePointByLength(newLength);
    if (CanMoveToNewPosition(mgr, position, cameraPosition)) {
      mPathLength = newLength;
      newPath = chosen;
    } else {
      position = EntityGOC()->Placement().mTranslation;
      mTargetSpeed = 0.f;
      mSpeed += blend * (0.f - mSpeed);
      pathId = mPathId;
      newPath = path;
    }

    const float newSpeed = mSpeed;
    const float magnetizationSpeed = mMagnetizationSpeed;
    const float maxStopSpeed = Properties< SLdrPathMovement >().x1c4_;
    const bool wasStopped = mStopped;
    TUniqueId stoppedAtId = mStoppedAtId;
    if (mTargetSpeed != 0.f) {
      mStopped = false;
    }
    const float oldTime = mPathTime;
    mPathTime = (__builtin_fabsf(spline.GetLength()) < 1e-05f ? 0.f : FastReciprocalF(spline.GetLength())) *
                mPathLength * spline.GetMaxTime();
    if (pathId == mPathId) {
      CheckTimeRangeEvents(mgr, oldTime, mPathTime);
    }
    if (!spline.IsClosed()) {
      if (mPathLength <= 0.f) {
        mPathLength = 0.f;
        mPathTime = 0.f;
        mStopped = true;
        QueueScriptMsgs(skSE_ReachedStart, mgr);
      } else if (mPathLength >= spline.GetLength()) {
        mPathLength = spline.GetLength();
        mStopped = true;
        mPathTime = spline.GetMaxTime();
        QueueScriptMsgs(skSE_ReachedEnd, mgr);
      }
    } else if (mPathLength < 0.f) {
      mPathLength += spline.GetLength();
      mPathTime += spline.GetMaxTime();
      if (pathId == mPathId) {
        CheckTimeRangeEvents(mgr, oldTime + spline.GetMaxTime(), mPathTime);
      }
    } else if (mPathLength >= spline.GetLength()) {
      mPathLength -= spline.GetLength();
      mPathTime -= spline.GetMaxTime();
      if (pathId == mPathId) {
        CheckTimeRangeEvents(mgr, oldTime - spline.GetMaxTime(), mPathTime);
      }
    }

    if (nearest == nullptr || mStoppedAtId != nearest->GetUniqueId() || pathId != mPathId ||
        (hasInput && !mStopped && SignOf(startLength - nearestLength) == SignOf(mTargetSpeed) &&
         SignOf(mPathLength - nearestLength) == SignOf(mTargetSpeed))) {
      QueueScriptMsgs(skSE_NoLongerStoppedAtPoint, mgr);
      if (CGameObjectComponent* const point = mgr.ObjectManager().ComponentById(mStoppedAtId)) {
        static_cast< CPathMovementMagnetizationPointGOC* >(point)->NotifyNoLongerStoppedAt(mgr);
      }
      stoppedAtId = kInvalidUniqueId;
    }

    const CVector3f tangent = spline.GetTangentByLength(mPathLength);
    if (mTargetSpeed != 0.f &&
        !CVector3f::IsAngleBetweenLessThan(oldTangent, tangent,
                                           CRelAngle::FromDegrees(Properties< SLdrPathMovement >().x1c0_)) &&
        __builtin_fabsf(CVector3f::Dot(direction, ProjectOnPlane(tangent, normal))) < minCos) {
      // The path turns too much there for where the stick points.
      mStopped = true;
      mPathLength = startLength;
    }
    if (mStopped) {
      mSpeed *= 1.f - powf(1.f - Properties< SLdrPathMovement >().x48_.EvaluateAt(
                                     Properties< SLdrPathMovement >().x1ac_, nullptr),
                           dt);
    }
    if (mStopped && !wasStopped) {
      const TUniqueId nearestId = nearest != nullptr ? nearest->GetUniqueId() : kInvalidUniqueId;
      if (nearest == nullptr || mStoppedAtId != nearestId) {
        QueueScriptMsgs(skSE_StoppedAtPoint, mgr);
        if (isAtPoint || (nearest != nullptr && __builtin_fabsf(nearestLength - mPathLength) < 0.1f)) {
          nearest->NotifyWasStoppedAt(mgr);
        }
        stoppedAtId = nearestId;
      }
    } else if (nearest != nullptr && mStoppedAtId != nearest->GetUniqueId()) {
      if (pathId != mPathId ||
          (path != nullptr && SignOf(startLength - nearestLength) != SignOf(mPathLength - nearestLength))) {
        QueueScriptMsgs(skSE_PassedOverPoint, mgr);
        nearest->NotifyWasPassedOver(mgr);
      } else if (mTargetSpeed == 0.f &&
                 (arrived || (__builtin_fabsf(__builtin_fabsf(newSpeed) + magnetizationSpeed) < maxStopSpeed &&
                              isDrawn && strongest <= mMagnetizationSpeed))) {
        QueueScriptMsgs(skSE_StoppedAtPoint, mgr);
        const TUniqueId nearestId = nearest->GetUniqueId();
        nearest->NotifyWasStoppedAt(mgr);
        stoppedAtId = nearestId;
      }
    }
    mStoppedAtId = stoppedAtId;

    const float turn = Properties< SLdrPathMovement >().x128_.EvaluateAt(magnitude, nullptr);
    if (turn <= 0.f) {
      EntityGOC()->SetTranslation(position);
    } else {
      const float t = 1.f - powf(1.f - turn, dt);
      const CTransform4f& xf = EntityGOC()->Placement().mTransform;
      CVector3f look = xf.GetColumn(2) * (1.f - t) + tangent * t;
      if (look.IsNormalizable()) {
        look.Normalize();
      } else {
        look = xf.GetColumn(2);
      }
      CVector3f up = Properties< SLdrPathMovement >().x160_.AsNormalized();
      if (__builtin_fabsf(CVector3f::Dot(up, look)) >= 0.99f) {
        up = Properties< SLdrPathMovement >().x16c_.AsNormalized();
      }
      const CVector3f right = CVector3f::Cross(look, up).AsNormalized();
      look = CVector3f::Cross(up, right);
      EntityGOC()->SetTransform(CTransform4f::FromColumns(-right, up, look, position));
    }
  }

  if (mPathId != pathId) {
    mPathId = pathId;
    if (newPath == nullptr) {
      mPathRebuiltSlot.reset();
      mPathMovedSlot.reset();
    } else {
      mPathRebuiltSlot = newPath->ConnectRebuildPathNotification(
          TFunctorR< void, CStateManager& >(this, &CPathMovementGOC::OnPathChanged));
      mPathMovedSlot = newPath->ConnectSplineTransformUpdatedNotification(
          TFunctorR< void, CStateManager& >(this, &CPathMovementGOC::OnPathChanged));
    }
  }
  HandleSpeedBasedPhaseDriving(mgr);
  mPathPosition = EntityGOC()->Placement().mTranslation;
}

void CPathMovementGOC::CacheSpeedExtents() {
  rstl::reserved_vector< rstl::pair< float, float >, 32 > extents;
  Properties< SLdrPathMovement >().x10_.FindMaximaAndMinima(extents);
  if (extents.size() == 0) {
    mMinSpeed = 0.f;
    mSpeedScale = 3.4028235e+38f;
    return;
  }
  mMinSpeed = 3.4028235e+38f;
  float maxSpeed = 0.f;
  for (const rstl::pair< float, float >& extent : extents) {
    mMinSpeed = CMath::FastMin(mMinSpeed, extent.second);
    maxSpeed = CMath::FastMax(maxSpeed, extent.second);
  }
  const float range = maxSpeed - mMinSpeed;
  mSpeedScale = __builtin_fabsf(range) < 1e-05f ? 3.4028235e+38f : FastReciprocalF(range);
}

void CPathMovementGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  RebuildSpeedBasedPhaseDriverUtil(mgr);
  if (IsReallyActive()) {
    SnapToInitialPath(mgr);
  }
}

void CPathMovementGOC::RebuildSpeedBasedPhaseDriverUtil(CStateManager& mgr) {
  if (HasLinkedObject(mgr.GetObjectManager(), skSL_SpeedPhase)) {
    if (mSpeedPhaseDriver.get() == nullptr) {
      mSpeedPhaseDriver.reset(NEW CPhaseDriverUtil());
    }
    mSpeedPhaseDriver->ClearCachedEntries();
    mSpeedPhaseDriver->AddCacheEntriesByLink(mgr, *this, skSL_SpeedPhase);
    if (IsReallyActive()) {
      mSpeedPhaseDriver->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      mSpeedPhaseDriver->ResetCachedEntries(mgr, *this, CPhaseDriverUtil::TTags());
      HandleSpeedBasedPhaseDriving(mgr);
    }
  } else if (mSpeedPhaseDriver.get() != nullptr) {
    mSpeedPhaseDriver->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    mSpeedPhaseDriver->ClearCachedEntries();
  }
}

void CPathMovementGOC::SnapToInitialPath(CStateManager& mgr) {
  const TUniqueId id = FindLinkedComponent_if(mgr.GetObjectManager(), skSL_InitialPath, skPathControl,
                                              NGOCUtils::CIsActiveGOCPredicate());
  if (CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id)) {
    CPathControlGOC& path = static_cast< CPathControlGOC& >(*component);
    mPathId = id;
    mPathLength = path.GetSpline().FindClosestLengthOnSpline(mPathLength, EntityGOC()->Placement().mTranslation);
    mPathPosition = EntityGOC()->Placement().mTranslation;
    mPathRebuiltSlot =
        path.ConnectRebuildPathNotification(TFunctorR< void, CStateManager& >(this, &CPathMovementGOC::OnPathChanged));
    mPathMovedSlot = path.ConnectSplineTransformUpdatedNotification(
        TFunctorR< void, CStateManager& >(this, &CPathMovementGOC::OnPathChanged));
  }
  mSnapped = true;
}

void CPathMovementGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mThinkSlot.SetActive(active);
  if (active && !mSnapped) {
    SnapToInitialPath(mgr);
  }
  if (mSpeedPhaseDriver.get() != nullptr) {
    if (active) {
      mSpeedPhaseDriver->SetUseExternalTimeOnCachedEntries(mgr, *this, true, -1, CPhaseDriverUtil::TTags());
      HandleSpeedBasedPhaseDriving(mgr);
    } else {
      mSpeedPhaseDriver->SetUseExternalTimeOnCachedEntries(mgr, *this, false, -1, CPhaseDriverUtil::TTags());
    }
  }
}

void CPathMovementGOC::HandleSpeedBasedPhaseDriving(CStateManager& mgr) {
  if (mSpeedPhaseDriver.get() != nullptr) {
    const float phase = CMath::Clamp(0.f, (__builtin_fabsf(mSpeed) - mMinSpeed) * mSpeedScale, 1.f);
    mSpeedPhaseDriver->SetPhaseOnCachedEntries(mgr, *this, phase, OriginatorOf(*this), -1, CPhaseDriverUtil::TTags());
  }
}

void CPathMovementGOC::OnPathChanged(CStateManager& mgr) {
  if (!IsReallyActive()) {
    return;
  }
  if (const CGameObjectComponent* const path = mgr.ObjectManager().ComponentById(mPathId)) {
    const CVector3f position =
        static_cast< const CPathControlGOC* >(path)->GetSpline().GetInterpolatedSplinePointByLength(mPathLength);
    EntityGOC()->SetTranslation(position);
    mPathPosition = position;
  }
}

bool CPathMovementGOC::CanMoveToNewPosition(const CStateManager& mgr, const CVector3f& position,
                                            const CVector3f& target) const {
  const SLdrPathMovement& props = Properties< SLdrPathMovement >();
  const float radius = AsReal(props.x1d0_);
  if (radius > 0.f) {
    const float distance = (position - target).MagSquared();
    if (distance < (EntityGOC()->Placement().mTranslation - target).MagSquared() && distance < radius * radius) {
      return false;
    }
  }
  return !props.x1d9_ || IsVisibleFromPosition(mgr, position, target);
}

bool CPathMovementGOC::IsVisibleFromPosition(const CStateManager& mgr, const CVector3f& position,
                                             const CVector3f& target) const {
  if (mVisibilityFilter.get() == nullptr) {
    return false;
  }
  const CFixedLengthRay ray(target, position);
  TPhysicsObjectId self = kInvalidPhysicsObjectId;
  if (const CPhysicsObject* const object = NEntityUtils::GetPhysicsObject(mgr, *EntityGOC())) {
    self = object->GetId();
  }
  NPhysicsTypes::CPhysicsNearList nearList;
  NPhysicsCollision::FindOverlap(*mgr.PhysicsWorld(), ray, self, nearList);
  const TUniqueId targetId = EntityGOC()->GetFirstComponentByComponentType(skScorableTarget);
  if (targetId != kInvalidUniqueId) {
    if (const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(targetId)) {
      const CScorableTargetGOC& scorable = static_cast< const CScorableTargetGOC& >(*component);
      for (NPhysicsTypes::CPhysicsNearList::iterator it = nearList.begin(); it != nearList.end();) {
        const CEntityGOC* const entity = NGOCUtils::GetEntityGOCByPhysicsId(*it, mgr);
        if (entity != nullptr && scorable.GetIgnoringEntityForLineOfSight(mgr, entity->GetUniqueId())) {
          it = nearList.erase(it, it + 1);
        } else {
          ++it;
        }
      }
    }
  }
  return nearList.empty() ||
         !NPhysicsCollision::RayIntersection_Boolean(*mgr.PhysicsWorld(), nearList, ray, *mVisibilityFilter);
}

void CPathMovementGOC::CheckTimeRangeEvents(CStateManager& mgr, float from, float to) {
  const SConnectionRange connections = GetConnectionRange(skSE_ReachedTime, skTimeCriteria);
  const float first = to < from ? to : from;
  const float last = to < from ? from : to;
  SConnectionRange::const_iterator it = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; it != end; ++it) {
    const SLdrScriptedMotionReachedTimeEventCriteria& criteria =
        static_cast< const SLdrScriptedMotionReachedTimeEventCriteria& >(*it->mCriteria);
    const float time = AsReal(criteria.x8_);
    if (IsTimeReached(time, from, to, first, last) &&
        IsDirection(criteria.mScriptedMotionReachedTimeDirection, from, to)) {
      QueueScriptMessagesForConnection(mgr, *it, rstl::rc_ptr< const SLdrActionPayload >(),
                                       NScriptMsg::SOriginator(EntityGOC()->GetUniqueId()));
    }
  }
}

COMPONENT_CONSTRUCT(CPathMovementGOC)
COMPONENT_SIZE(CPathMovementGOC)
