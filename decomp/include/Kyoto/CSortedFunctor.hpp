#pragma once

#include "rstl/TSignal.hpp"
#include "types.h"

// A function and its place in a list of them. The names in it are guesses.
template < typename F >
class CSortedFunctor {
public:
  inline CSortedFunctor(int order, const F& functor) : mOrder(order), mFunctor(functor) {}

  inline const F& GetFunctor() const { return mFunctor; }
  inline bool operator<(const CSortedFunctor& other) const { return mOrder < other.mOrder; }

private:
  int mOrder;
  F mFunctor;
};
