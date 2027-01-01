#pragma once

#include "rstl/list.hpp"
#include "rstl/pair.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/type_traits.hpp"
#include "types.h"

// A callback: a method and its object, or a plain function. What the Connect... functions take.
template < typename R, typename... Args >
class TFunctorR {
public:
  class CObject;

  TFunctorR() = default;
  template < typename T >
  inline TFunctorR(T* object, R (T::*method)(Args...))
  : mObject(reinterpret_cast< CObject* >(object))
  , mMethod(reinterpret_cast< R (CObject::*)(Args...) >(method))
  , mFunction(nullptr) {}
  template < typename T >
  inline TFunctorR(const T* object, R (T::*method)(Args...) const)
  : mObject(reinterpret_cast< CObject* >(const_cast< T* >(object)))
  , mMethod(reinterpret_cast< R (CObject::*)(Args...) >(method))
  , mFunction(nullptr) {}
  inline explicit TFunctorR(R (*function)(Args...))
  : mObject(reinterpret_cast< CObject* >(this))
  , mMethod(reinterpret_cast< R (CObject::*)(Args...) >(&TFunctorR::InvokeFreeFunction))
  , mFunction(function) {}
  R InvokeFreeFunction(Args... args) const { return mFunction(args...); }

  inline TFunctorR(const TFunctorR& other)
  : mObject(nullptr), mMethod(nullptr), mFunction(nullptr) {
    mObject = other.mObject;
    mMethod = other.mMethod;
    mFunction = other.mFunction;
    // For a plain function mMethod is the functor's own, which calls it.
    if (mFunction != nullptr) {
      mObject = reinterpret_cast< CObject* >(this);
    }
  }

  inline TFunctorR& operator=(const TFunctorR& other) {
    if (this != &other) {
      mObject = other.mObject;
      mMethod = other.mMethod;
      mFunction = other.mFunction;
      if (mFunction != nullptr) {
        mObject = reinterpret_cast< CObject* >(this);
      }
    }
    return *this;
  }

  inline R operator()(Args... args) const { return (mObject->*mMethod)(args...); }
  inline explicit operator bool() const { return mObject != nullptr || mMethod != nullptr; }
  // For a plain function mObject is only the functor itself.
  inline bool operator==(const TFunctorR& other) const {
    return mMethod == other.mMethod && mFunction == other.mFunction &&
           (mFunction != nullptr || mObject == other.mObject);
  }

private:
  CObject* mObject;
  R (CObject::*mMethod)(Args...); // no typedef: the checker reads the type from the layout
  R (*mFunction)(Args...);
};

// Who connected to a signal owns one of these: the callback goes with it.
class ISlot {
public:
  virtual ~ISlot() {}
  virtual void Clear() = 0;
  virtual void MakeSignalNull() = 0;
};

template < typename Signal, typename Iterator >
class TSlot : public ISlot {
public:
  inline TSlot(Signal* signal, const Iterator& it) : mCallback(it), mSignal(signal) {}
  ~TSlot() override { Disconnect(); }

  void Clear() override {
    Disconnect();
    mSignal = nullptr;
  }
  void MakeSignalNull() override { mSignal = nullptr; }

private:
  inline void Disconnect() {
    if (mSignal != nullptr) {
      mSignal->mCallbacks.erase(mCallback);
    }
  }

  Iterator mCallback;
  Signal* mSignal;

  friend Signal;
};

template < typename R, typename... Args >
class TSignalR {
  typedef TFunctorR< R, Args... > functor;
  typedef rstl::list< rstl::pair< ISlot*, functor > > callbacks;
  typedef TSlot< TSignalR, typename callbacks::iterator > slot;

public:
  inline TSignalR() {}
  // Only the callbacks move: their slots still know the old signal.
  inline TSignalR(TSignalR&& other) : mCallbacks(rstl::move(other.mCallbacks)) {}
  TSignalR& operator=(const TSignalR&) = default;
  inline ~TSignalR() {
    for (typename callbacks::iterator it = mCallbacks.begin(); it != mCallbacks.end(); ++it) {
      it->first->MakeSignalNull();
    }
  }

  inline bool HasCallbacks() const { return !mCallbacks.empty(); } // the name is a guess

  inline int GetCallbackCount() const { return mCallbacks.size(); }  // this one too

  // Nobody is told: only for signals that start again. The name is a guess.
  inline void Clear() { mCallbacks = callbacks(); }

  // As above, but everybody is told.
  inline void DisconnectAll() {
    for (typename callbacks::iterator it = mCallbacks.begin(); it != mCallbacks.end(); ++it) {
      it->first->MakeSignalNull();
    }
    for (typename callbacks::iterator it = mCallbacks.begin(), last = mCallbacks.end(); it != last;) {
      it = mCallbacks.erase(it);
    }
  }

  // The result's type is a guess: an owner of one pointer.
  rstl::single_ptr< ISlot > Connect(const functor& callback) {
    slot* added = NEW slot(this, mCallbacks.end());
    added->mCallback = mCallbacks.push_back(rstl::pair< ISlot*, functor >(added, callback));
    return rstl::single_ptr< ISlot >(added);
  }

  inline void Send(Args... args) const {
    for (typename callbacks::iterator it = mCallbacks.begin(); it != mCallbacks.end();) {
      const functor& callback = it->second;
      ++it;
      callback(args...);
    }
  }

  // Gives what the last one says, or without any what's the default.
  template < typename T = R >
  inline typename std::enable_if< !rstl::is_void< T >::value, T >::type Emit(Args... args) const {
    for (typename callbacks::iterator it = mCallbacks.begin(); it != mCallbacks.end();) {
      const functor& callback = it->second;
      ++it;
      if (it == mCallbacks.end()) {
        return callback(args...);
      }
      callback(args...);
    }
    return R();
  }

  // True when nobody says no. The name is a guess.
  inline bool SendUntilFalse(Args... args) const {
    for (typename callbacks::iterator it = mCallbacks.begin(); it != mCallbacks.end();) {
      const functor& callback = it->second;
      ++it;
      if (!callback(args...)) {
        return false;
      }
    }
    return true;
  }

private:
  callbacks mCallbacks;

  friend slot;
  static_assert(sizeof(slot) == 0x18, "wrong size of a slot");
};
