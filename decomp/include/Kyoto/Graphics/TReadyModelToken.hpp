#pragma once

#include "Kyoto/CToken.hpp"

// A model that is used once all that belongs to it is there. A guess from where the drawn models have these two fields.
template < typename T >
struct TReadyModelToken {
  inline explicit TReadyModelToken(const TCachedToken< T >& model) : mReady(false), mModel(model) { mModel.Lock(); }

  inline T* Get() const { return mReady ? mModel.GetLast() : nullptr; }

  bool mReady;
  TCachedToken< T > mModel;
};
