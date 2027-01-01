#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "nn/hid.hpp"
#include "types.h"

// What the player does with the two halves of a gamepad: jerks and shakes count as buttons.
enum EVirtualButtons {
  kVB_RightBeatForward = 0x2,
  kVB_RightBeatBack = 0x4,
  kVB_RightBeatRight = 0x8,
  kVB_RightBeatLeft = 0x10,
  kVB_RightBeatDown = 0x20,
  kVB_RightBeatUp = 0x40,
  kVB_LeftBeatForward = 0x80,
  kVB_LeftBeatBack = 0x100,
  kVB_LeftBeatRight = 0x200,
  kVB_LeftBeatLeft = 0x400,
  kVB_LeftBeatDown = 0x800,
  kVB_LeftBeatUp = 0x1000,
  kVB_RightShake = 0x2000,
  kVB_LeftShake = 0x4000
}; // the names of the values are guesses

// The motion sensors of a gamepad's two halves, made into axes and buttons. The names of the fields are guesses.
class CNXSixAxisAnalysis {
public:
  struct SBeatTimers {
    float mLeft;
    float mRight;
    float mLeftBack;
    float mRightBack;
  };

  inline CNXSixAxisAnalysis()
  : mVirtualButtons(0)
  , mBeatZ()
  , mBeatX()
  , mBeatY()
  , mLeftShake(0.f)
  , mRightShake(0.f)
  , mLeftAcceleration(CVector3f::skZeroVector)
  , mRightAcceleration(CVector3f::skZeroVector)
  , mLeftAngularVelocity(CVector3f::skZeroVector)
  , mRightAngularVelocity(CVector3f::skZeroVector)
  , mLeftTiltX(0.f)
  , mLeftTiltY(0.f)
  , mRightTiltX(0.f)
  , mRightTiltY(0.f)
  , mLeftDown(CVector3f::skDownVector)
  , mRightDown(CVector3f::skDownVector)
  , mLeftRestingAcceleration(0.f)
  , mRightRestingAcceleration(0.f)
  , mResetLeftCursor(true)
  , mResetRightCursor(true)
  , mLeftCursor(CVector2f::skZeroVector)
  , mRightCursor(CVector2f::skZeroVector)
  , mLeftCursorVelocity(CVector2f::skZeroVector)
  , mRightCursorVelocity(CVector2f::skZeroVector)
  , mLeftCursorCenter(CVector3f::skZeroVector)
  , mRightCursorCenter(CVector3f::skZeroVector)
  , mLeftCursorPitch(0.f)
  , mRightCursorPitch(0.f) {}

  // From where on a jerk starts to count, and from where on it goes on counting.
  static void SetBeatAccelerationThresholds(const CVector3f& start, const CVector3f& hold);
  void Update(const nn::hid::SixAxisSensorState& left, const nn::hid::SixAxisSensorState& right, float dt);
  void ResetLeftCursor();
  void ResetRightCursor();

  inline uint GetVirtualButtons() const { return mVirtualButtons; }
  inline const CVector3f& GetLeftAcceleration() const { return mLeftAcceleration; }
  inline const CVector3f& GetRightAcceleration() const { return mRightAcceleration; }
  inline const CVector3f& GetLeftAngularVelocity() const { return mLeftAngularVelocity; }
  inline const CVector3f& GetRightAngularVelocity() const { return mRightAngularVelocity; }
  inline float GetLeftTiltX() const { return mLeftTiltX; }
  inline float GetLeftTiltY() const { return mLeftTiltY; }
  inline float GetRightTiltX() const { return mRightTiltX; }
  inline float GetRightTiltY() const { return mRightTiltY; }
  inline const CVector3f& GetLeftDown() const { return mLeftDown; }
  inline const CVector3f& GetRightDown() const { return mRightDown; }
  inline float GetLeftRestingAcceleration() const { return mLeftRestingAcceleration; }
  inline float GetRightRestingAcceleration() const { return mRightRestingAcceleration; }
  inline const CVector2f& GetLeftCursor() const { return mLeftCursor; }
  inline const CVector2f& GetRightCursor() const { return mRightCursor; }
  inline const CVector2f& GetLeftCursorVelocity() const { return mLeftCursorVelocity; }
  inline const CVector2f& GetRightCursorVelocity() const { return mRightCursorVelocity; }

private:
  void UpdateMotion(const nn::hid::SixAxisSensorState& state, float dt, CVector3f& angularVelocity, CVector3f& down,
                    float& restingAcceleration, CVector3f& acceleration, float& tiltY, float& tiltX);
  void UpdateCursor(const nn::hid::SixAxisSensorState& state, bool& reset, CVector2f& cursor, CVector2f& velocity,
                    CVector3f& center, float& pitch);
  void UpdateBeatDetection(float& timer, float acceleration, EVirtualButtons button, float dt, float start, float hold);
  void UpdateShakeDetection(float& timer, const CVector3f& acceleration, EVirtualButtons button, float dt, float duration,
                            float start, float hold);

  static CVector3f sBeatStart;
  static CVector3f sBeatHold;

  uint mVirtualButtons;
  SBeatTimers mBeatZ; // how long each has been going on
  SBeatTimers mBeatX;
  SBeatTimers mBeatY;
  float mLeftShake;
  float mRightShake;
  CVector3f mLeftAcceleration;
  CVector3f mRightAcceleration;
  CVector3f mLeftAngularVelocity;
  CVector3f mRightAngularVelocity;
  float mLeftTiltX; // from -1 to 1 all the way around
  float mLeftTiltY;
  float mRightTiltX;
  float mRightTiltY;
  CVector3f mLeftDown;
  CVector3f mRightDown;
  float mLeftRestingAcceleration;
  float mRightRestingAcceleration;
  bool mResetLeftCursor;
  bool mResetRightCursor;
  CVector2f mLeftCursor;
  CVector2f mRightCursor;
  CVector2f mLeftCursorVelocity;
  CVector2f mRightCursorVelocity;
  CVector3f mLeftCursorCenter;
  CVector3f mRightCursorCenter;
  float mLeftCursorPitch;
  float mRightCursorPitch;
};
CHECK_SIZEOF(CNXSixAxisAnalysis, 0xe0);
