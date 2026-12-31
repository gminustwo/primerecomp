#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "types.h"

class CFinalInput;
class CStateManager;

// The part of the aiming cursor that knows only sticks, gyro and time. All field names are guesses.
class CSharedAimingCursor {
public:
  enum EPlayerOrbitingState { kPO_NotOrbiting, kPO_Orbiting };
  enum ECursorState { kCS_Free, kCS_OrbitScan, kCS_Disabled };

  inline CSharedAimingCursor() { Reset(); }

  void Update(CStateManager& mgr, const CFinalInput& input, EPlayerOrbitingState orbiting,
              ECursorState state, bool& showMessage);
  bool GetOffScreen() const;

  inline void Reset() {
    mStick = CVector2f(0.f, 0.f);
    mGyro = CVector2f(0.f, 0.f);
    mSum = CVector2f(0.f, 0.f);
    mBounded = CVector2f(0.f, 0.f);
    mCursor = CVector2f(0.f, 0.f);
    mNormalizedOffset = CVector2f(0.f, 0.f);
    mCenteringFrom = CVector2f(0.f, 0.f);
    x38_ = 0.f;
    mCenteringTime = 0.f;
    x40_ = 0.f;
    x44_ = 0.f;
    x48_ = 0.f;
    x4c_ = 0.f;
    x50_ = false;
    x51_ = false;
  }

  inline const CVector2f& GetSum() const { return mSum; }
  inline const CVector2f& GetBounded() const { return mBounded; }
  inline const CVector2f& GetCursor() const { return mCursor; }
  inline const CVector2f& GetNormalizedOffset() const { return mNormalizedOffset; }

private:
  CVector2f mStick;
  CVector2f mGyro;
  CVector2f mSum;
  CVector2f mBounded;
  CVector2f mCursor;
  CVector2f mNormalizedOffset;
  CVector2f mCenteringFrom;
  float x38_;
  float mCenteringTime;
  float x40_;
  float x44_;
  float x48_;
  float x4c_;
  bool x50_;
  bool x51_;
};
CHECK_SIZEOF(CSharedAimingCursor, 0x54);
