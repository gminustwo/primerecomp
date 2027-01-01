#pragma once

#include "types.h"

// Values going over into others. The name and those of the fields are guesses.
template < typename T >
struct STimedTransition {
  inline STimedTransition(const T& from, const T& to, float duration)
  : mFrom(from), mTo(to), mDuration(duration), mElapsed(0.f) {}

  T mFrom;
  T mTo;
  float mDuration;
  float mElapsed;
};
