#pragma once

#include "Kyoto/Animation/CAnimValues.hpp"
#include "types.h"

class CAnim;
class CAnimTransLink;
class CAnimTransTarget;
class CChar;
class CGraphAnim;
class CGraphNode;

// How to start an animation, with what is found out on the way. The names of the fields are guesses.
class CAnimParms {
public:
  // The game inlines it; the name is a guess.
  inline explicit CAnimParms(int anim)
  : mAnim(anim)
  , mChannel(-1)
  , mNoTransition(false)
  , mLoop(0)
  , mNoFade(false)
  , x8_(true)
  , mHasRate(false)
  , mNoPhase(false)
  , mTimeOffset(0.f)
  , mRate(0.f)
  , mTransitionFlags(0)
  , mAnimToPlay(nullptr)
  , mRoot(nullptr)
  , mPrevious(nullptr)
  , mPreviousAnim(nullptr)
  , mTransition(nullptr)
  , mResult(nullptr)
  , mPhase(0.f)
  , mPhaseTime(0.f)
  , mRandomSeed(uint(-1)) {}

  // Whether the new one starts where the old one is.
  bool SetupPhaseTransition(const CChar& chr, const CAnimTransLink& link) const;

  int mAnim;
  signed char mChannel;     // -1: the animation's
  bool mNoTransition;
  bool mLoop;         // CAnimValues::kLF_Loop
  bool mNoFade;
  bool x8_;
  bool mHasRate;
  bool mNoPhase;
  mutable float mTimeOffset;
  float mRate;
  mutable short mTransitionFlags;
  mutable const CAnim* mAnimToPlay;
  mutable CGraphNode* mRoot;              // of what plays there
  mutable CGraphNode* mPrevious;          // which the new one takes the place of
  mutable CGraphAnim* mPreviousAnim;
  mutable const CAnimTransTarget* mTransition;
  mutable CGraphNode* mResult;
  mutable float mPhase;
  mutable float mPhaseTime;
  mutable uint mRandomSeed; // -1: none
};
CHECK_SIZEOF(CAnimParms, 0x58);
CHECK_OFFSETOF(CAnimParms, mTimeOffset, 0xc);
CHECK_OFFSETOF(CAnimParms, mAnimToPlay, 0x18);
CHECK_OFFSETOF(CAnimParms, mTransition, 0x38);
CHECK_OFFSETOF(CAnimParms, mPhase, 0x48);
CHECK_OFFSETOF(CAnimParms, mRandomSeed, 0x50);
