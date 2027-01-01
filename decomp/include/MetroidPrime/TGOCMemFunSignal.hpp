#pragma once

#include "rstl/TSignal.hpp"
#include "rstl/blocked_queue.hpp"
#include "types.h"

class CGOCSlotHandle;
template < typename T, typename... Args >
class TGOCMemFunSignal;

// What a slot knows of its signal. The name is a guess.
class IGOCSignal {
public:
  virtual void Remove(CGOCSlotHandle* slot) = 0;
  virtual void SetSlotActive(CGOCSlotHandle* slot, bool active) = 0;
  virtual void SetRequiresSorting(CGOCSlotHandle* slot) = 0;
  virtual ~IGOCSignal() {}
};

// A member of whoever listens to one of the signals below: listening ends with it. It is in two
// rings of the signal's: all slots, and those that are active.
class alignas(64) CGOCSlotHandle {
public:
  inline CGOCSlotHandle()
  : mNext(nullptr), mSignal(nullptr), mPrev(nullptr), mNextOfAll(nullptr), mPrevOfAll(nullptr) {}
  inline ~CGOCSlotHandle() { Disconnect(); }

  // Inlined by most callers, though the game has it too.
  inline void SetActive(bool active) {
    if (mSignal != nullptr) {
      mSignal->SetSlotActive(this, active);
    }
  }
  void Clear();
  inline void Disconnect() {
    if (mSignal != nullptr) {
      mSignal->Remove(this);
      mSignal = nullptr;
    }
  }

  inline IGOCSignal* GetSignal() const { return mSignal; }
  inline bool IsActive() const { return mNext != nullptr; } // the name is a guess

protected:
  // The names of the fields are guesses.
  CGOCSlotHandle* mNext;
  IGOCSignal* mSignal;
  CGOCSlotHandle* mPrev;
  CGOCSlotHandle* mNextOfAll;
  CGOCSlotHandle* mPrevOfAll;

private:
  CGOCSlotHandle(const CGOCSlotHandle&) = delete;
  CGOCSlotHandle& operator=(const CGOCSlotHandle&) = delete;

  template < typename T, typename... Args >
  friend class TGOCMemFunSignal;
};
CHECK_SIZEOF(CGOCSlotHandle, 0x40);

// A slot that calls a method. T is the base all listeners share.
template < typename T, typename... Args >
class TGOCSlotHandleMemFun : public CGOCSlotHandle {
public:
  inline TGOCSlotHandleMemFun() : mObject(nullptr), mMethod(nullptr) {}
  template < typename D >
  inline TGOCSlotHandleMemFun(D& object, void (D::*method)(Args...))
  : mObject(&object), mMethod(static_cast< void (T::*)(Args...) >(method)) {}
  // For a listener without an object yet.
  template < typename D >
  inline TGOCSlotHandleMemFun(D* object, void (D::*method)(Args...))
  : mObject(object), mMethod(static_cast< void (T::*)(Args...) >(method)) {}

  inline void SetObject(T* object) { mObject = object; }
  template < typename D >
  inline void SetMethod(void (D::*method)(Args...)) {
    mMethod = static_cast< void (T::*)(Args...) >(method);
  }
  inline void operator()(Args... args) const { (mObject->*mMethod)(args...); }

private:
  T* mObject;
  void (T::*mMethod)(Args...);
};

// Calls the active ones of its slots. While it does, changes wait in a queue; only removing works
// at once.
template < typename T, typename... Args >
class TGOCMemFunSignal : public IGOCSignal {
public:
  typedef TGOCSlotHandleMemFun< T, Args... > slot;
  typedef TFunctorR< void, const slot&, Args... > composer;

  inline TGOCMemFunSignal() : mEmitting(false) {
    mSlots.mNext = mSlots.mPrev = mSlots.mNextOfAll = mSlots.mPrevOfAll = &mSlots;
    mSlots.mSignal = this;
  }

  void Remove(CGOCSlotHandle* slot) override {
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
  void SetSlotActive(CGOCSlotHandle* slot, bool active) override {
    if (mEmitting) {
      const SSlotChange change = {slot, active ? kC_Activate : kC_Deactivate};
      mChanges.push_back(change);
    } else if (active) {
      if (slot->mNext == nullptr) { // it goes behind the last active one before it
        CGOCSlotHandle* prev = slot;
        do {
          prev = prev->mPrevOfAll;
        } while (prev->mNext == nullptr);
        slot->mNext = prev->mNext;
        slot->mPrev = prev;
        slot->mNext->mPrev = slot;
        slot->mPrev->mNext = slot;
      }
    } else {
      Deactivate(slot);
    }
  }
  void SetRequiresSorting(CGOCSlotHandle* slot) override {}
  inline ~TGOCMemFunSignal() override {}

  // The game inlines this one.
  inline void Connect(CGOCSlotHandle& slot) {
    if (slot.mSignal == this) {
      return;
    }
    slot.Disconnect();
    slot.mSignal = this;
    slot.mNextOfAll = &mSlots;
    slot.mPrevOfAll = mSlots.mPrevOfAll;
    mSlots.mPrevOfAll = &slot;
    slot.mPrevOfAll->mNextOfAll = &slot;
    Add(&slot);
  }

  // The game inlines this one; the name is a guess.
  inline void DisconnectAll() {
    IGOCSignal* self = this;
    while (mSlots.mNextOfAll != &mSlots) {
      self->Remove(mSlots.mNextOfAll);
    }
  }

  // The composer calls the slot, or whatever else it wants to do with it.
  void EmitComposed(Args... args, const composer& call) {
    mEmitting = true;
    for (CGOCSlotHandle* it = mSlots.mNext; it != &mSlots; it = it->mNext) {
      call(static_cast< const slot& >(*it), args...);
    }
    mEmitting = false;
    for (typename changes::iterator it = mChanges.begin(); it != mChanges.end(); ++it) {
      switch (it->mChange) {
      case kC_Activate:
        SetSlotActive(it->mSlot, true);
        break;
      case kC_Deactivate:
        SetSlotActive(it->mSlot, false);
        break;
      case kC_Add:
        Add(it->mSlot);
        break;
      }
    }
    mChanges.clear();
  }

  inline void Emit(Args... args) {
    struct SSimpleEmitter {
      void operator()(const slot& to, Args... args) { to(args...); }
    };
    SSimpleEmitter emitter;
    EmitComposed(args..., composer(&emitter, &SSimpleEmitter::operator()));
  }

private:
  enum EChange { kC_Activate, kC_Deactivate, kC_Add };
  struct SSlotChange {
    CGOCSlotHandle* mSlot;
    EChange mChange;
  };
  typedef rstl::blocked_queue< SSlotChange, 32 > changes;

  inline void Deactivate(CGOCSlotHandle* slot) {
    if (slot->mNext != nullptr) {
      slot->mNext->mPrev = slot->mPrev;
      slot->mPrev->mNext = slot->mNext;
      slot->mPrev = nullptr;
      slot->mNext = nullptr;
    }
  }
  inline void Add(CGOCSlotHandle* slot) {
    if (mEmitting) {
      SSlotChange change = {slot, kC_Add};
      mChanges.push_back(rstl::move(change));
    } else {
      slot->mNext = &mSlots;
      slot->mPrev = mSlots.mPrev;
      mSlots.mPrev = slot;
      slot->mPrev->mNext = slot;
    }
  }

  slot mSlots; // both rings end here
  bool mEmitting;
  changes mChanges;
};

class CDataEnumValue;
class CEntityGOC;
class CGameObjectComponent;
class CSpecialCaseTouchVisitor;
class CStateManager;

// All kinds of signals the components use. The names are guesses.
typedef TGOCMemFunSignal< CGameObjectComponent, const CEntityGOC& > TTransformSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, const float > TFrameSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, const CStateManager&, const float > TRenderFrameSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager& > TStateSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, const CStateManager& > TRenderStateSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, bool > TVisibilitySignal;
typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, CSpecialCaseTouchVisitor& > TTouchVisitorSignal;
typedef TGOCMemFunSignal< CGameObjectComponent, CStateManager&, const CDataEnumValue&, const float, const float >
    TInventorySignal;
