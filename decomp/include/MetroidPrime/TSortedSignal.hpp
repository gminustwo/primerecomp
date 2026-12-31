#pragma once

#include "Kyoto/CSortedFunctor.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Functions that are called one after the other, in the order they were given. The game inlines it; the names are guesses.
template < typename... Args >
class TSortedSignal {
public:
  typedef TFunctorR< void, Args... > functor;

  inline TSortedSignal() : mUnsorted(false) {}

  inline void Connect(const functor& callback, int order) {
    NContainerUtils::make_room(mCallbacks, mCallbacks.size() + 1);
    mCallbacks.push_back(CSortedFunctor< functor >(order, callback));
    mUnsorted = true;
  }

  inline void Send(Args... args) {
    if (mUnsorted) {
      rstl::sort(mCallbacks.begin(), mCallbacks.end());
      mUnsorted = false;
    }
    for (const CSortedFunctor< functor >& callback : mCallbacks) {
      callback.GetFunctor()(args...);
    }
  }

private:
  rstl::vector< CSortedFunctor< functor > > mCallbacks;
  bool mUnsorted;
};
