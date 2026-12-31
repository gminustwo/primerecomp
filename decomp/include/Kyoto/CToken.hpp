#pragma once

#include "Kyoto/CObjectReference.hpp"
#include "rstl/new.hpp"
#include "types.h"

class CObjectTag;

// Whatever a resource is made into.
class IObj {
public:
  virtual ~IObj() {}
};

// One that belongs to somebody else's class.
template < typename T >
class TObjOwnerDerivedFromIObj : public IObj {
public:
  inline explicit TObjOwnerDerivedFromIObj(T* owned) : mOwned(owned) {}
  ~TObjOwnerDerivedFromIObj() override { delete mOwned; }

  inline T* GetOwned() const { return mOwned; }

private:
  T* mOwned;
};

// A counted hold on a loaded or loadable resource; one that is locked loads it and keeps it.
class CToken {
public:
  inline CToken() : mReference(nullptr), mLocked(false) {}
  CToken(CObjectReference* reference);
  CToken(IObj* object, const CObjectTag* tag); // one that isn't in the store
  CToken(const CToken& other);
  CToken(CToken&& other);
  ~CToken();
  CToken& operator=(const CToken& other);
  CToken& operator=(CToken&& other);

  void Lock();
  void Unlock();
  IObj* GetObj();

  inline bool IsLocked() const { return mLocked; }
  inline bool HasReference() const { return mReference != nullptr; }
  inline const CObjectTag& GetObjectTag() const { return mReference->GetObjectTag(); }
  inline int GetStoreId() const { return mReference->GetStoreId(); } // the name is a guess
  // The name is a guess.
  inline bool IsLoaded() const { return mLocked && mReference->IsLoaded(); }
  inline bool HasLoaded() const { return mReference->IsLoaded(); } // for whomever; the name is a guess

private:
  void RemoveRef();

  CObjectReference* mReference;
  bool mLocked;
};
CHECK_SIZEOF(CToken, 0x10);

template < typename T >
class TLockedToken;

template < typename T >
class TToken : public CToken {
public:
  inline TToken() {}
  inline TToken(const CToken& other) : CToken(other) {}
  inline TToken(const TToken& other) : CToken(other) {}
  inline TToken(TToken&& other) : CToken(static_cast< CToken&& >(other)) {}
  inline TToken(const TLockedToken< T >& other) : CToken(other) {} // copied even from a temporary one
  TToken& operator=(const TToken& other) = default;
  inline explicit TToken(T* object) : CToken(NEW TObjOwnerDerivedFromIObj< T >(object), nullptr) {}
  inline TToken(T* object, const CObjectTag& tag)
  : CToken(NEW TObjOwnerDerivedFromIObj< T >(object), &tag) {}

  inline T* GetT() {
    return static_cast< TObjOwnerDerivedFromIObj< T >* >(CToken::GetObj())->GetOwned();
  }
};

// Keeps where the object is.
template < typename T >
class TCachedToken : public TToken< T > {
public:
  inline TCachedToken(const CToken& other) : TToken< T >(other), mItem(nullptr) {}

  // Null until it is loaded. The name is a guess.
  inline T* TryCache() {
    if (mItem == nullptr && this->IsLoaded()) {
      mItem = this->GetT();
    }
    return mItem;
  }
  // The same for those who only ask whether it is there: what it gave isn't looked at again. The name is a guess.
  inline bool TryToCache() {
    if (mItem == nullptr) {
      if (!this->IsLoaded()) {
        return false;
      }
      mItem = this->GetT();
    }
    return true;
  }
  // Null when nobody asked yet. The names of these three are guesses, too.
  inline T* GetLast() const { return mItem; }
  inline bool IsAvailable() const { return mItem != nullptr || this->IsLoaded(); }
  inline T* GetCached() {
    if (mItem == nullptr) {
      mItem = this->GetT();
    }
    return mItem;
  }
  // Forgets where it was, too. The name is a guess.
  inline void UnlockAndForget() {
    mItem = nullptr;
    this->Unlock();
  }

private:
  T* mItem;
};

// Loaded from the start.
template < typename T >
class TLockedToken : public TToken< T > {
public:
  inline TLockedToken(const CToken& other) : TToken< T >(other), mItem(this->GetT()) {}
  inline explicit TLockedToken(T* object) : TToken< T >(object), mItem(object) { this->Lock(); }
  inline TLockedToken(T* object, const CObjectTag& tag) : TToken< T >(object, tag), mItem(object) {
    this->Lock();
  }
  inline TLockedToken(const TLockedToken& other) : TToken< T >(other), mItem(other.mItem) { this->Lock(); }
  inline TLockedToken(TLockedToken&& other)
  : TToken< T >(static_cast< TToken< T >&& >(other)), mItem(other.mItem) {}
  TLockedToken& operator=(const TLockedToken& other) = default;

  inline T* operator->() const { return mItem; }
  inline T* operator*() const { return mItem; }

private:
  T* mItem;
};
