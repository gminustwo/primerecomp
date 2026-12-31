#include "MetroidPrime/Player/CPlayerStuckTrackerMP1.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "rstl/optional_object.hpp"
#include "libm.h"

template < typename T, int N >
static inline rstl::optional_object< T >
GetElementBoundsCheck(const rstl::reserved_circular_buffer< T, N >& v, int idx) {
  if (idx >= v.size()) {
    return rstl::optional_object< T >();
  }
  return v[idx];
}

static inline CVector3f InputVector(const CVector2f& input) {
  return CVector3f(input.GetX(), input.GetY(), 0.f);
}

CPlayerStuckTrackerMP1::CPlayerStuckTrackerMP1() {}

void CPlayerStuckTrackerMP1::AddState(EPlayerState state, const CVector3f& position,
                                      const CVector3f& velocity, const CVector2f& input) {
  mStates.push_front(state);
  mPositions.push_front(position);
  mVelocities.push_front(velocity);
  mInputs.push_front(input);
}

bool CPlayerStuckTrackerMP1::IsPlayerStuck() const {
  if (mStates.size() != 20) {
    return false;
  }
  const float kFrameTime = 1.f / 30.f;
  const CVector3f newestVelocity = *GetElementBoundsCheck(mVelocities, 0);
  CAABox velocityBounds(newestVelocity, newestVelocity);
  const CVector3f newestPosition = *GetElementBoundsCheck(mPositions, 0);
  CAABox positionBounds(newestPosition, newestPosition);
  const CVector3f newestInput = InputVector(*GetElementBoundsCheck(mInputs, 0));
  CAABox inputBounds(newestInput, newestInput);
  float distance = 0.f;
  int stateChanges = 0;
  float minSpeed = newestVelocity.Magnitude();
  float minVerticalSpeed = __builtin_fabsf(newestVelocity.GetY());
  for (int i = 1; i < 20; ++i) {
    const CVector3f delta =
        *GetElementBoundsCheck(mPositions, i - 1) - *GetElementBoundsCheck(mPositions, i);
    const float deltaSq = delta.MagSquared();
    if (deltaSq > __FLT_EPSILON__) {
      distance += FastSqrtF(deltaSq);
    }
    positionBounds.AccumulateBounds(*GetElementBoundsCheck(mPositions, i));
    const CVector3f velocity = *GetElementBoundsCheck(mVelocities, i);
    velocityBounds.AccumulateBounds(velocity);
    const float speed = velocity.Magnitude();
    minSpeed = speed < minSpeed ? speed : minSpeed;
    const float verticalSpeed = __builtin_fabsf(velocity.GetY());
    minVerticalSpeed = verticalSpeed < minVerticalSpeed ? verticalSpeed : minVerticalSpeed;
    inputBounds.AccumulateBounds(InputVector(*GetElementBoundsCheck(mInputs, i)));
    stateChanges += *GetElementBoundsCheck(mStates, i - 1) != *GetElementBoundsCheck(mStates, i);
  }
  const float height = positionBounds.GetMaxPoint().GetY() - positionBounds.GetMinPoint().GetY();
  const bool stopped = distance < kFrameTime || distance < minSpeed * kFrameTime ||
                       height < kFrameTime || height < minVerticalSpeed * kFrameTime;
  if (stateChanges == 0 && *GetElementBoundsCheck(mStates, 0) == kPS_StartingJump) {
    const float inputRange = (inputBounds.GetMaxPoint() - inputBounds.GetMinPoint()).Magnitude();
    CAABox inputWithZero(inputBounds.GetMinPoint(), inputBounds.GetMaxPoint());
    inputWithZero.AccumulateBounds(CVector3f::skZeroVector);
    const float inputExtent = (inputWithZero.GetMaxPoint() - inputWithZero.GetMinPoint()).Magnitude();
    if (stopped && (inputRange > 1.5f || inputExtent < 0.01f || newestVelocity.GetY() < -100.f)) {
      return true;
    }
  }
  return false;
}

void CPlayerStuckTrackerMP1::ResetStats() {
  mStates.clear();
  mPositions.clear();
  mVelocities.clear();
  mInputs.clear();
}
