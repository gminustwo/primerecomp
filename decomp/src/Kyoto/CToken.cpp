#include "Kyoto/CToken.hpp"

CToken::CToken(CObjectReference* reference) : mReference(reference), mLocked(false) {
  mReference->AddReference();
}

CToken::CToken(IObj* object, const CObjectTag* tag)
: mReference(NEW CObjectReference(rstl::auto_ptr< IObj >(object), tag)), mLocked(false) {
  mReference->AddReference();
  Lock();
}

void CToken::Lock() {
  if (!mLocked) {
    mReference->Lock();
    mLocked = true;
  }
}

CToken::CToken(const CToken& other) : mReference(other.mReference), mLocked(false) {
  if (mReference != nullptr) {
    mReference->AddReference();
    if (other.mLocked) {
      Lock();
    }
  }
}

CToken::CToken(CToken&& other) {
  CObjectReference* const reference = other.mReference;
  other.mReference = nullptr;
  mReference = reference;
  const bool locked = other.mLocked;
  other.mLocked = false;
  mLocked = locked;
}

CToken::~CToken() {
  if (mReference != nullptr) {
    if (mLocked) {
      mReference->Unlock();
    }
    RemoveRef();
  }
}

void CToken::RemoveRef() {
  if (mReference != nullptr && mReference->RemoveReference()) {
    delete mReference;
  }
}

IObj* CToken::GetObj() {
  Lock();
  return mReference->GetObject();
}

void CToken::Unlock() {
  if (mLocked) {
    mReference->Unlock();
    mLocked = false;
  }
}

CToken& CToken::operator=(const CToken& other) {
  if (&other != this) {
    if (mReference != nullptr) {
      Unlock();
      RemoveRef();
    }
    mReference = other.mReference;
    if (mReference != nullptr) {
      mReference->AddReference();
      if (other.mLocked) {
        Lock();
      }
    }
  }
  return *this;
}

CToken& CToken::operator=(CToken&& other) {
  if (&other != this) {
    if (mReference != nullptr) {
      Unlock();
      RemoveRef();
    }
    mReference = other.mReference;
    other.mReference = nullptr;
    mLocked = other.mLocked;
    other.mLocked = false;
  }
  return *this;
}
