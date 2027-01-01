#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "types.h"

// One thing going over into another. The names of the fields are guesses.
struct STransition {
  TUniqueId mTo = kInvalidUniqueId;
  TUniqueId mFrom = kInvalidUniqueId;
  STransition* mSource = nullptr; // instead of mFrom, when it was itself still going over
  float mTimeLeft = 0.f;
  float mInverseDuration = 1.f;
  bool mInUse = false;

  inline bool IsActive() const { return mInUse && mTimeLeft > 0.f; }
};
CHECK_SIZEOF(STransition, 0x20);

// Transitions that began before the last one was over: each goes on in what the next one comes from.
class CTransitionTree {
public:
  typedef TFunctorR< void, const STransition&, void* > TTransitionCallback;

  CTransitionTree();
  ~CTransitionTree();

  void AddTransition(TUniqueId to, TUniqueId from, float duration);
  // Tells how much each thing counts now.
  void Update(float dt, void (*accumulate)(TUniqueId id, float weight, void* user), void* user);
  void EnumerateActiveTransitions(TTransitionCallback callback, void* user);
  bool HasActiveTransition();

private:
  STransition* FindFreeTransition();
  void UpdateRecursive(float dt, STransition* parent, STransition& transition, float weight,
                       void (*accumulate)(TUniqueId id, float weight, void* user), void* user);
  void RecursiveKillSrcTransition(STransition& transition);

  rstl::array< STransition, 4 > mTransitions;
  STransition* mNewest;
};
CHECK_SIZEOF(CTransitionTree, 0x88);
