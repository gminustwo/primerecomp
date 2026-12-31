#pragma once

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

// The names of the fields are guesses.
class CControllerAxis {
public:
  inline CControllerAxis() : mChange(0.f), mValue(0.f), mChangeScale(1.f), mValueScale(1.f) {}
  CControllerAxis(CInputStream& in);

  bool operator==(const CControllerAxis& other) const;
  void Clear();
  inline void PutTo(COutputStream& out) const {
    out.WriteReal32(mChange);
    out.WriteReal32(mValue);
    out.WriteReal32(mChangeScale);
    out.WriteReal32(mValueScale);
  }

  inline float GetChange() const { return mChange; }
  inline float GetValue() const { return mValue; }
  inline float GetPreviousValue() const { return mValue - mChange; }
  inline void SetValue(float value) {
    mChange = value - mValue;
    mValue = value;
  }
  inline void SetValue(float value, float smallestChange, float largestChange) {
    mChange = CMath::Clamp(smallestChange, value - mValue, largestChange);
    mValue = value;
  }

private:
  float mChange;
  float mValue;
  float mChangeScale;
  float mValueScale;
};
CHECK_SIZEOF(CControllerAxis, 0x10);

class CControllerButton {
public:
  inline CControllerButton() { Reset(); }
  CControllerButton(CInputStream& in);

  void PutTo(COutputStream& out) const;
  void Clear();

  inline bool IsHeld() const { return mHeld; }
  inline bool IsPressed() const { return mPressed; }
  inline bool IsReleased() const { return mReleased; }
  inline bool HasAny() const { return mHeld || mPressed || mReleased; }
  inline bool IsSame(const CControllerButton& other) const {
    return mHeld == other.mHeld && mPressed == other.mPressed && mReleased == other.mReleased;
  }
  inline void Reset() {
    mHeld = false;
    mPressed = false;
    mReleased = false;
  }
  inline void ClearEvents() {
    mPressed = false;
    mReleased = false;
  }
  // A change that takes back the last one leaves no event.
  inline void SetHeld(bool held) {
    if (mHeld == held) {
      return;
    }
    if (held) {
      if (mReleased) {
        mReleased = false;
      } else {
        mPressed = true;
      }
    } else if (mPressed) {
      mPressed = false;
    } else {
      mReleased = true;
    }
    mHeld = held;
  }
  // What a device says about it now, whatever happened before.
  inline void Update(bool held) {
    const bool wasHeld = mHeld;
    mHeld = held;
    mPressed = !wasHeld && held;
    mReleased = wasHeld && !held;
  }

private:
  uchar mHeld : 1;
  uchar mPressed : 1;
  uchar mReleased : 1;
};
CHECK_SIZEOF(CControllerButton, 1);

// What a controller says in a frame. The names of the fields are guesses.
class CControllerGamepadData {
public:
  CControllerGamepadData();
  CControllerGamepadData(CInputStream& in);
  ~CControllerGamepadData();
  CControllerGamepadData(const CControllerGamepadData&) = default;
  CControllerGamepadData& operator=(const CControllerGamepadData&) = default;

  void PutTo(COutputStream& out) const;
  bool IsCloseEnough(const CControllerGamepadData& other) const;
  void ClearTouchScreenData();
  void ClearButtonStates();
  void ClearAxes();
  bool HasAnyPhysicalInput() const;
  bool HasAnyLeftMotionInput() const;
  bool HasAnyRightMotionInput() const;

  inline bool IsHeld(int button) const { return mButtons[button].IsHeld(); }
  inline const CVector2f& GetCursorPosition() const { return mCursorPosition; }
  inline const CControllerAxis& GetAxis(int axis) const { return mAxes[axis]; }
  inline const CControllerButton& GetButton(int button) const { return mButtons[button]; }

  // For the devices, which fill it in.
  inline bool GetIsConnected() const { return x0_; }
  inline void SetIsConnected(bool connected) { x0_ = connected; }
  inline void SetWasDisconnected(bool disconnected) { x1_ = disconnected; }
  inline bool GetWasDisconnected() const { return x1_; }
  inline void SetAnyMotion(bool left, bool right) {
    mAnyLeftMotion = left;
    mAnyRightMotion = right;
  }
  inline uint GetVirtualButtons() const { return xc_; }
  inline void SetVirtualButtons(uint buttons) { xc_ = buttons; }
  inline CControllerAxis& Axis(int axis) { return mAxes[axis]; }
  inline CControllerButton& Button(int button) { return mButtons[button]; }
  inline CControllerButton& VirtualButton(int button) { return x34c_[button]; }
  inline CControllerButton& Touch(int touch) { return mTouches[touch]; }

  // The axes become the other's, and what is held becomes an event where it changes.
  inline void Follow(const CControllerGamepadData& other) {
    for (int i = 0; i < mAxes.capacity(); ++i) {
      mAxes[i] = other.mAxes[i];
    }
    for (int i = 0; i < mButtons.capacity(); ++i) {
      mButtons[i].SetHeld(other.mButtons[i].IsHeld());
    }
    for (int i = 0; i < x34c_.capacity(); ++i) {
      x34c_[i].SetHeld(other.x34c_[i].IsHeld());
    }
    for (int i = 0; i < mTouches.capacity(); ++i) {
      mTouches[i].SetHeld(other.mTouches[i].IsHeld());
    }
  }
  inline void ClearButtonEvents() {
    for (int i = 0; i < mButtons.capacity(); ++i) {
      mButtons[i].ClearEvents();
    }
    for (int i = 0; i < x34c_.capacity(); ++i) {
      x34c_[i].ClearEvents();
    }
    for (int i = 0; i < mTouches.capacity(); ++i) {
      mTouches[i].ClearEvents();
    }
  }

private:
  bool x0_;
  bool x1_;
  bool mAnyLeftMotion;
  bool mAnyRightMotion;
  CVector2f mCursorPosition;
  int xc_;
  rstl::reserved_vector< CControllerAxis, 42 > mAxes;
  rstl::reserved_vector< CControllerButton, 147 > mButtons;
  rstl::reserved_vector< CControllerButton, 14 > x34c_;
  rstl::reserved_vector< CControllerButton, 5 > mTouches;
};
CHECK_SIZEOF(CControllerGamepadData, 0x36c);
