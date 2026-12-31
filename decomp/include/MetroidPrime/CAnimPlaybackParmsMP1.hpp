#pragma once

#include "types.h"

// Which animation to play, and how.
class CAnimPlaybackParmsMP1 {
public:
  enum ELoop { kL_Default = -1, kL_No, kL_Yes }; // guesses

  inline CAnimPlaybackParmsMP1(int anim, ELoop loop, bool noTransition)
  : mAnim(anim), mLoop(loop), mNoTransition(noTransition) {}

  inline int GetAnimationId() const { return mAnim; }
  inline ELoop GetLoop() const { return mLoop; }
  inline bool GetNoTransition() const { return mNoTransition; }

private:
  int mAnim;
  ELoop mLoop;
  bool mNoTransition; // guess: the GameCube game's parameter after the looping one
};
CHECK_SIZEOF(CAnimPlaybackParmsMP1, 0xc);
