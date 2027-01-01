#pragma once

#include "types.h"

// How a message on the head-up display is shown. Only what the memos of a level use; most names are guesses.
class CHUDMemoParmsMP1 {
public:
  // The names are the GameCube game's.
  inline CHUDMemoParmsMP1(float displayTime, bool clearMemoWindow, bool fadeOutOnly = false,
                          bool hintMemo = false, bool xb = true, int priority = 0)
  : mPriority(priority)
  , mDisplayTime(displayTime)
  , mClearMemoWindow(clearMemoWindow)
  , mFadeOutOnly(fadeOutOnly)
  , mHintMemo(hintMemo)
  , xb_(xb)
  , xc_(true)
  , x10_(0.f) {}

  inline int GetPriority() const { return mPriority; }
  inline float GetDisplayTime() const { return mDisplayTime; }
  inline bool IsClearMemoWindow() const { return mClearMemoWindow; }
  inline bool IsFadeOutOnly() const { return mFadeOutOnly; }
  inline bool IsHintMemo() const { return mHintMemo; }
  inline bool GetXb() const { return xb_; }
  inline bool GetXc() const { return xc_; }
  inline float GetX10() const { return x10_; }

private:
  int mPriority; // guess: a lower one doesn't replace a message that is on
  float mDisplayTime;
  bool mClearMemoWindow;
  bool mFadeOutOnly;
  bool mHintMemo;
  bool xb_; // it goes on during cinematics
  bool xc_;
  float x10_; // guess: the delay before it begins
};
CHECK_SIZEOF(CHUDMemoParmsMP1, 0x14);
