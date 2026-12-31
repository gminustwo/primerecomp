#include "MetroidPrime/Player/CSharedAimingCursor.hpp"

#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Input/IController.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NControlMapper.hpp"

// How far the cursor may leave the middle, in halves of the screen.
static constexpr float kBoundX = 1.12f;
static constexpr float kBoundY = 1.0963f;
static constexpr float kEpsilon = 1.1920929e-7f;

static inline float GetAnalog(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command,
                              CCommandFrame::EFilterMode mode = CCommandFrame::kFM_Unfiltered) {
  return mgr.GetCommandFrame().GetAnalogInput(NControlCommands::GetDataEnumValueForCommand(command), input, mode);
}

static inline bool GetHeld(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command,
                           CCommandFrame::EFilterMode mode = CCommandFrame::kFM_Unfiltered) {
  return mgr.GetCommandFrame().GetDigitalHeldInput(NControlCommands::GetDataEnumValueForCommand(command), input, mode);
}

static inline bool GetPressed(const CStateManager& mgr, const CFinalInput& input, NControlCommands::ECommand command,
                              CCommandFrame::EFilterMode mode) {
  return mgr.GetCommandFrame().GetDigitalPressedInput(NControlCommands::GetDataEnumValueForCommand(command), input,
                                                      mode);
}

static inline float EvaluateSigned(const CFinalInput& input, int spline, float value) {
  const float result = NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(spline))
                           .EvaluateAt(__builtin_fabsf(value), nullptr);
  return value >= 0.f ? result : -result;
}

static inline float GetOutsideOffset(float sum, float cursor, float range) {
  if (__builtin_fabsf(sum) > 1.f) {
    const float offset = 1.f - __builtin_fabsf(sum);
    return (cursor >= 0.f ? offset : -offset) / (range * 2.f - 1.f);
  }
  return 0.f;
}

static inline void WrapAround(float& sum, float& gyro, float range) {
  if (range > kEpsilon) {
    while (sum > range * 2.f) {
      sum -= range * 4.f;
      gyro -= range * 4.f;
    }
    while (sum < range * -2.f) {
      sum += range * 4.f;
      gyro += range * 4.f;
    }
  }
}

void CSharedAimingCursor::Update(CStateManager& mgr, const CFinalInput& input, EPlayerOrbitingState orbiting,
                                 ECursorState state, bool& showMessage) {
  const float dt = input.GetDeltaTime();
  const bool showCenter = GetHeld(mgr, input, NControlCommands::kC_ShowPointerCenter);
  const float rangeX = GetAnalog(mgr, input, NControlCommands::kC_PointerRangeX);
  const float rangeY = GetAnalog(mgr, input, NControlCommands::kC_PointerRangeY);
  const float centeringTime = GetAnalog(mgr, input, NControlCommands::kC_PointerCenteringTime);
  const float fadeSpeed = GetAnalog(mgr, input, NControlCommands::kC_PointerFadeSpeed);
  const float innerRange = GetAnalog(mgr, input, NControlCommands::kC_PointerInnerRange);
  const float outerRange = GetAnalog(mgr, input, NControlCommands::kC_PointerOuterRange);
  const float outerTime = GetAnalog(mgr, input, NControlCommands::kC_PointerOuterTime);
  const bool aimInOrbit = GetHeld(mgr, input, NControlCommands::kC_AimWithStick);
  const bool aimFree = GetHeld(mgr, input, NControlCommands::kC_AimWithStick2);

  const float offset = __builtin_fabsf(mNormalizedOffset.GetX());
  if (offset > outerRange || (x44_ > 0.f && offset > innerRange)) {
    if (x44_ <= outerTime) {
      x44_ += dt;
    }
  } else {
    x44_ = CMath::FastMax(0.f, x44_ - dt);
  }

  bool due = false;
  if (GetHeld(mgr, input, NControlCommands::kC_PointerIsMoved)) {
    x40_ = 0.f;
  } else if (x40_ < 0.5f) {
    const float speed = NControlMapper::GetControlSpline(input, NControlCommands::EControlSpline(0))
                            .EvaluateAt(CMath::FastMax(0.f, __builtin_fabsf(mSum.GetX())), nullptr);
    if (speed > 0.f) {
      x40_ += dt;
      due = x40_ >= 0.5f;
    }
  }
  due = due || x44_ > outerTime;
  showMessage = showCenter && due;
  if (due || !showCenter) {
    x40_ = 0.f;
    x44_ = 0.f;
  }

  bool showing = false;
  if (x4c_ > 0.f) {
    showing = true;
    x4c_ -= dt;
  }
  if (showMessage) {
    x4c_ = 0.083333336f;
  }
  if (x48_ > 0.f) {
    x48_ -= dt;
  }

  const bool wasShown = x50_;
  x50_ = GetHeld(mgr, input, NControlCommands::kC_ShowPointerCenter);
  const bool centerInOrbit = GetHeld(mgr, input, NControlCommands::kC_CenterPointerInOrbit);
  bool reset = true;
  if (state != kCS_Disabled && !(orbiting == kPO_Orbiting && centerInOrbit)) {
    reset = showing || (!wasShown && x50_) || showMessage;
  }

  bool centered = true;
  bool move = false;
  bool center = GetHeld(mgr, input, NControlCommands::kC_CenterPointer, CCommandFrame::kFM_Filtered);
  if (!center) {
    const bool once =
        GetPressed(mgr, input, NControlCommands::kC_CenterPointerOnce, CCommandFrame::kFM_Filtered);
    center = (orbiting == kPO_Orbiting && !aimInOrbit) || once || (orbiting == kPO_NotOrbiting && !aimFree) || reset ||
             x48_ > 0.f;
    if (!center) {
      centered = state == kCS_OrbitScan;
      move = true;
    }
  }
  if (center) {
    if (reset) {
      mCenteringFrom = CVector2f(0.f, 0.f);
      mCenteringTime = 0.f;
    } else if (!GetHeld(mgr, input, NControlCommands::kC_CenterPointer) &&
               !GetPressed(mgr, input, NControlCommands::kC_CenterPointerOnce, CCommandFrame::kFM_Unfiltered)) {
      move = true;
    } else if (__builtin_fabsf(mCenteringTime) < 0.00001f) {
      const float x = CMath::FastMin(1.f, rangeX) + 0.12f;
      const float y = CMath::FastMin(1.f, rangeY) + (kBoundY - 1.f);
      const float length = FastSqrtF(x * x + y * y);
      mCenteringFrom = mBounded;
      mCenteringTime = centeringTime * mBounded.Magnitude() / length;
    }
    if (!move) {
      mStick = CVector2f(0.f, 0.f);
      mGyro = CVector2f(0.f, 0.f);
      x48_ = GetAnalog(mgr, input, NControlCommands::kC_PointerCenterDelay);
      if (IController* const controller = mgr.GetFinalInput().GetController()) {
        controller->ResetLeftCursor(0);
        controller->ResetRightCursor(0);
      } else {
        x50_ = false;
      }
    }
  }
  if (move) {
    const float weight = GetAnalog(mgr, input, NControlCommands::kC_PointerStickWeight);
    const float left = GetAnalog(mgr, input, NControlCommands::kC_PointerLeft, CCommandFrame::kFM_Filtered);
    const float right = GetAnalog(mgr, input, NControlCommands::kC_PointerRight, CCommandFrame::kFM_Filtered);
    const float up = GetAnalog(mgr, input, NControlCommands::kC_PointerUp, CCommandFrame::kFM_Filtered);
    const float down = GetAnalog(mgr, input, NControlCommands::kC_PointerDown, CCommandFrame::kFM_Filtered);
    mStick = CVector2f(weight * (rangeX * (right - left)) + (1.f - weight) * mStick.GetX(),
                       (1.f - weight) * mStick.GetY() - weight * (rangeY * (down - up)));
    const float gyroLeft = GetAnalog(mgr, input, NControlCommands::kC_GyroLeft, CCommandFrame::kFM_Filtered);
    const float gyroRight = GetAnalog(mgr, input, NControlCommands::kC_GyroRight, CCommandFrame::kFM_Filtered);
    const float gyroUp = GetAnalog(mgr, input, NControlCommands::kC_GyroUp, CCommandFrame::kFM_Filtered);
    const float gyroDown = GetAnalog(mgr, input, NControlCommands::kC_GyroDown, CCommandFrame::kFM_Filtered);
    mGyro.SetX(gyroRight - gyroLeft + mGyro.GetX());
    mGyro.SetY(mGyro.GetY() - (gyroDown - gyroUp));
  }

  const CVector2f sum(mGyro.GetX() + mStick.GetX(), mGyro.GetY() + mStick.GetY());
  mSum = sum;
  mCenteringTime = CMath::FastMax(0.f, mCenteringTime - input.GetDeltaTime());
  const float left = centeringTime > 0.f ? mCenteringTime / centeringTime : 0.f;
  const CVector2f from = mCenteringFrom * left;
  mSum.SetX(from.GetX() + mSum.GetX());
  mSum.SetY(from.GetY() + mSum.GetY());

  const bool inBox = GetHeld(mgr, input, NControlCommands::kC_PointerInBox);
  const bool inEllipse = GetHeld(mgr, input, NControlCommands::kC_PointerInEllipse);
  if (inBox || inEllipse) {
    if (inBox) {
      mSum = CVector2f(CMath::Clamp(-rangeX, mSum.GetX(), rangeX), CMath::Clamp(-rangeY, mSum.GetY(), rangeY));
    }
    if (inEllipse && rangeX > kEpsilon && rangeY > kEpsilon) {
      mSum = CVector2f(mSum.GetX() * ReciprocalEstimateF(rangeX), mSum.GetY() * ReciprocalEstimateF(rangeY));
      if (mSum.GetX() * mSum.GetX() + mSum.GetY() * mSum.GetY() > 1.f) {
        mSum.Normalize();
      }
      mSum = CVector2f(rangeX * mSum.GetX(), rangeY * mSum.GetY());
    }
    if (!close_enough(mGyro, svector2_Identity, 0.0001f)) {
      mGyro.SetX(mSum.GetX() - sum.GetX() + mGyro.GetX());
      mGyro.SetY(mSum.GetY() - sum.GetY() + mGyro.GetY());
    }
  } else {
    // All the way around.
    float sumX = mSum.GetX();
    float gyroX = mGyro.GetX();
    WrapAround(sumX, gyroX, rangeX);
    mSum.SetX(sumX);
    mGyro.SetX(gyroX);
    float sumY = mSum.GetY();
    float gyroY = mGyro.GetY();
    WrapAround(sumY, gyroY, rangeY);
    mSum.SetY(sumY);
    mGyro.SetY(gyroY);
  }

  mCursor.SetX(EvaluateSigned(input, 4, mSum.GetX()));
  mCursor.SetY(EvaluateSigned(input, 3, mSum.GetY()));
  const float length = mCursor.Magnitude();
  if (centered) {
    if (length < x38_ || !x51_) {
      x38_ = length;
    }
    if (fadeSpeed > 0.f) {
      x51_ = true;
      x38_ = CMath::FastMax(0.f, x38_ - dt * fadeSpeed);
    } else {
      x38_ = 0.f;
    }
  } else if (x51_) {
    x38_ += dt * fadeSpeed;
    if (length <= x38_) {
      x51_ = false;
    }
  }
  if (x51_) {
    mCursor = mCursor.AsNormalizedOrZero() * x38_;
  }

  const float x = mSum.GetX();
  mNormalizedOffset.SetX(GetOutsideOffset(x, mCursor.GetX(), rangeX));
  const float y = mSum.GetY();
  mNormalizedOffset.SetY(GetOutsideOffset(y, mCursor.GetY(), rangeY));
  mBounded = CVector2f(CMath::Clamp(-kBoundX, x, kBoundX), CMath::Clamp(-kBoundY, y, kBoundY));
}

bool CSharedAimingCursor::GetOffScreen() const { return false; }
