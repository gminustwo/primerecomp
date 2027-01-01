#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGOCSlot;
class CStateManager;

// What a slot calls, and for which component.
template < typename F >
struct SGOCCallback {
  inline SGOCCallback() : mFunction(), mComponent(0) {}
  inline SGOCCallback(const F& function, TUniqueId component) : mFunction(function), mComponent(component) {}

  F mFunction;
  TUniqueId mComponent;
};

// What a slot knows of its signal. The name is a guess.
class IGOCSlotSignal {
public:
  virtual void Remove(CGOCSlot* slot) = 0;
  virtual void SetSlotActive(CGOCSlot* slot, bool active) = 0;
};

// Like CGOCSlotHandle, but it calls a functor: whoever has it needn't be a component. It is in two rings of the
// signal's: all slots, and those that are active.
class alignas(64) CGOCSlot {
public:
  typedef SGOCCallback< TFunctorR< void, const CStateManager&, const float > > callback; // no other kind exists

  inline CGOCSlot() : mNext(nullptr), mSignal(nullptr), mPrev(nullptr), mNextOfAll(nullptr), mPrevOfAll(nullptr) {}
  inline ~CGOCSlot() {
    if (mSignal != nullptr) {
      mSignal->Remove(this);
    }
  }

  // The game inlines these; the names are guesses.
  inline bool IsConnected() const { return mSignal != nullptr; }
  inline void SetActive(bool active) {
    if (mSignal != nullptr && (mNext != nullptr) != active) {
      mSignal->SetSlotActive(this, active);
    }
  }
  inline void Disconnect() {
    if (mSignal != nullptr) {
      mSignal->Remove(this);
      mSignal = nullptr;
    }
  }

private:
  // The names of the fields are guesses.
  CGOCSlot* mNext;
  IGOCSlotSignal* mSignal;
  callback mCallback;
  CGOCSlot* mPrev;
  CGOCSlot* mNextOfAll;
  CGOCSlot* mPrevOfAll;

  CGOCSlot(const CGOCSlot&) = delete;
  CGOCSlot& operator=(const CGOCSlot&) = delete;

  template < typename Callback >
  friend class TGOCBaseSignal;
};
CHECK_SIZEOF(CGOCSlot, 0x80);

// Calls the active ones of its slots. Those that come while it does get their turn at the next one, though they are
// on the list already.
template < typename Callback >
class TGOCBaseSignal : public IGOCSlotSignal {
public:
  inline TGOCBaseSignal() : mEmitting(false) {
    mSlots.mNext = mSlots.mPrev = mSlots.mNextOfAll = mSlots.mPrevOfAll = &mSlots;
    mSlots.mSignal = this;
    mOrder.reserve(512);
  }

  void Remove(CGOCSlot* slot) override {
    if (slot == &mSlots) {
      return;
    }
    Deactivate(slot);
    slot->mNextOfAll->mPrevOfAll = slot->mPrevOfAll;
    slot->mPrevOfAll->mNextOfAll = slot->mNextOfAll;
    slot->mNextOfAll = nullptr;
    slot->mPrevOfAll = nullptr;
    slot->mSignal = nullptr;
  }
  void SetSlotActive(CGOCSlot* slot, bool active) override {
    if (!active) {
      Deactivate(slot);
    } else if (slot->mNext == nullptr) { // it goes behind the last active one before it
      CGOCSlot* prev = slot;
      do {
        prev = prev->mPrevOfAll;
      } while (prev->mNext == nullptr);
      slot->mNext = prev->mNext;
      slot->mPrev = prev;
      slot->mNext->mPrev = slot;
      slot->mPrev->mNext = slot;
    }
  }
  virtual ~TGOCBaseSignal() {}
  virtual void Connect(CGOCSlot* slot, CStateManager& mgr, const Callback& callback) = 0;

protected:
  void ConnectInternal(CGOCSlot* slot, const Callback& callback) {
    if (slot->mSignal != this) {
      slot->mSignal = this;
      slot->mCallback = callback;
      slot->mNextOfAll = &mSlots;
      slot->mPrevOfAll = mSlots.mPrevOfAll;
      mSlots.mPrevOfAll = slot;
      slot->mPrevOfAll->mNextOfAll = slot;
      slot->mNext = &mSlots;
      slot->mPrev = mSlots.mPrev;
      mSlots.mPrev = slot;
      slot->mPrev->mNext = slot;
      if (mEmitting) {
        AddToOrder(slot);
      }
    }
    slot->SetActive(true);
  }

  // A slot that a callback removes or stops is still on the list, but isn't called.
  template < typename Emitter >
  void EmitInternal(Emitter& emitter) {
    mEmitting = true;
    mOrder.clear();
    for (CGOCSlot* it = mSlots.mNext; it != &mSlots; it = it->mNext) {
      AddToOrder(it);
    }
    for (int i = 0; i < mOrder.size(); ++i) {
      const CGOCSlot* slot = mOrder[i];
      if (slot->mSignal == this && slot->mNext != nullptr) {
        emitter(slot->mCallback);
      }
    }
    mEmitting = false;
  }

private:
  inline void Deactivate(CGOCSlot* slot) {
    if (slot->mNext != nullptr) {
      slot->mNext->mPrev = slot->mPrev;
      slot->mPrev->mNext = slot->mNext;
      slot->mPrev = nullptr;
      slot->mNext = nullptr;
    }
  }
  inline void AddToOrder(CGOCSlot* slot) {
    if (uint(mOrder.size() + 1) > uint(mOrder.capacity())) {
      mOrder.reserve(ulong(long(mOrder.capacity())) + 512);
    }
    mOrder.push_back(slot);
  }

  CGOCSlot mSlots; // both rings end here
  rstl::vector< CGOCSlot* > mOrder;
  bool mEmitting;
};

template < typename A, typename B, typename Callback >
struct TSimpleEmitter2 {
  inline TSimpleEmitter2(A a, B b) : mA(a), mB(b) {}
  inline void operator()(const Callback& callback) const { callback.mFunction(mA, mB); }

  A mA;
  B mB;
};

template < typename A, typename B >
class TGOCSignal2 : public TGOCBaseSignal< SGOCCallback< TFunctorR< void, A, B > > > {
public:
  typedef SGOCCallback< TFunctorR< void, A, B > > callback;

  void Connect(CGOCSlot* slot, CStateManager& mgr, const callback& callback) override {
    this->ConnectInternal(slot, callback);
  }
  // The game inlines it; the name is a guess.
  inline void Emit(A a, B b) {
    TSimpleEmitter2< A, B, callback > emitter(a, b);
    this->EmitInternal(emitter);
  }
};

// The name is a guess: it is called for the effects of the animated characters.
typedef TGOCSignal2< const CStateManager&, const float > TRenderFunctorSignal;
CHECK_SIZEOF(TRenderFunctorSignal, 0x100);
