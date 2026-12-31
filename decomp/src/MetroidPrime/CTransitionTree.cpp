#include "MetroidPrime/CTransitionTree.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"

CTransitionTree::CTransitionTree() : mNewest(nullptr) {}

CTransitionTree::~CTransitionTree() {}

void CTransitionTree::AddTransition(TUniqueId to, TUniqueId from, float duration) {
  STransition* transition = FindFreeTransition();
  if (mNewest != nullptr) {
    transition->mTo = to;
    transition->mSource = mNewest;
  } else {
    transition->mTo = to;
    transition->mFrom = from;
  }
  transition->mTimeLeft = duration;
  transition->mInverseDuration = FastReciprocalF(duration);
  transition->mInUse = true;
  mNewest = transition;
}

// The oldest one makes room when there is none left.
STransition* CTransitionTree::FindFreeTransition() {
  for (int i = 0; i < 4; ++i) {
    if (!mTransitions[i].mInUse) {
      return &mTransitions[i];
    }
  }
  STransition* parent = nullptr;
  STransition* oldest = mNewest;
  if (oldest == nullptr) {
    return nullptr;
  }
  while (oldest->mSource != nullptr) {
    parent = oldest;
    oldest = oldest->mSource;
  }
  if (parent == nullptr) {
    return nullptr;
  }
  parent->mSource = nullptr;
  parent->mFrom = oldest->mTo;
  RecursiveKillSrcTransition(*oldest);
  return oldest;
}

void CTransitionTree::Update(float dt, void (*accumulate)(TUniqueId id, float weight, void* user), void* user) {
  if (mNewest != nullptr) {
    UpdateRecursive(dt, nullptr, *mNewest, 1.f, accumulate, user);
  }
}

void CTransitionTree::UpdateRecursive(float dt, STransition* parent, STransition& transition, float weight,
                                      void (*accumulate)(TUniqueId id, float weight, void* user), void* user) {
  if (!(transition.mTimeLeft > 0.f)) {
    return;
  }
  transition.mTimeLeft = CMath::NeonMax(transition.mTimeLeft - dt, 0.f);
  const float left = transition.mTimeLeft * transition.mInverseDuration;
  if (transition.mSource != nullptr) {
    UpdateRecursive(dt, &transition, *transition.mSource, left * weight, accumulate, user);
  } else if (accumulate != nullptr) {
    accumulate(transition.mFrom, left * weight, user);
  }
  if (accumulate != nullptr) {
    accumulate(transition.mTo, (1.f - left) * weight, user);
  }
  if (transition.mTimeLeft == 0.f) {
    if (transition.mSource != nullptr) {
      RecursiveKillSrcTransition(*transition.mSource);
      transition.mSource = nullptr;
    }
    if (parent != nullptr) {
      parent->mSource = nullptr;
      parent->mFrom = transition.mTo;
    }
    if (mNewest == &transition) {
      mNewest = nullptr;
    }
    transition = STransition();
  }
}

void CTransitionTree::EnumerateActiveTransitions(TTransitionCallback callback, void* user) {
  for (int i = 0; i < 4; ++i) {
    if (mTransitions[i].IsActive()) {
      callback(mTransitions[i], user);
    }
  }
}

bool CTransitionTree::HasActiveTransition() {
  for (int i = 0; i < 4; ++i) {
    if (mTransitions[i].IsActive()) {
      return true;
    }
  }
  return false;
}

void CTransitionTree::RecursiveKillSrcTransition(STransition& transition) {
  if (transition.mSource != nullptr) {
    RecursiveKillSrcTransition(*transition.mSource);
  }
  transition = STransition();
}
